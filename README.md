# BABU-Lang — Telugu vaari computer bhasha

BABU-Lang is a Telugu-inspired programming language invented and developed by **Kashetty Sai Kiran**, alongside his co-creators from **Team Silly Snippets**: **Vakacharla Gayathri Prasad Baba, Yelakonda Ram Suhas, Charugundla Nithya Santhoshini, and Muskaan Hameed**. The project aims to bring Telugu-inspired syntax into modern programming while supporting contemporary development capabilities.It is a programming language designed to make programming more accessible through familiar Telugu terminology expressed in Latin-script transliteration. The long-term goal is a complete, usable language with its own runtime, standard library, CLI, editor tools, AI-friendly documentation, and eventually BABU-Lang Studio. The project is intentionally not a direct Telugu translation of Python, Java, C++, or any other language. Instead, it aims to develop a coherent language philosophy and direction that can serve both beginners and professional developers.

## Current status

BABU-Lang is currently an experimental C++17 interpreter MVP. It is not production-ready, is not a complete compiler, and cannot yet be installed as an independent BABU-Lang distribution.

The repository currently demonstrates:

- lexer and parser/evaluator implementation
- integer, floating-point, and string literals
- mutable variables and constants in legacy MVP syntax
- arithmetic and string concatenation
- `kriya` functions
- `pampu` return values
- `chupi(...)` output
- UTF-8 strings, including Telugu text
- basic source-location diagnostics
- a one-file command-line interface
- a C++ JSON-RPC language server for current-MVP diagnostics, completion, hover and definitions
- a VS Code extension with `.babu` recognition, syntax highlighting, LSP support and a real Run button

Conditions, loops, collections, comments, input, modules, classes, a standard library, AST/IR stages, native compilation, standalone distribution, language-server tooling, BABU Studio and regional-language expansion are not implemented.

The authoritative normative Version 1 language contract is [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md). The current C++ interpreter is an older MVP and does not implement that full V1 contract. [docs/mvp-syntax.md](docs/mvp-syntax.md) records current interpreter behavior only.

## Build and run the MVP

The only build prerequisite is a C++17 compiler such as `g++` and GNU Make,
both available in GitHub Codespaces. From the repository root:

```sh
make
./babu examples/greeting.babu
./babu examples/addition.babu
make test
```

`make` builds the `babu` executable. It accepts one `.babu` source file and
 prints output to the terminal. The greeting command prints `Namaste
 Hyderabad`; the addition command prints `7 + 5 = 12`. `make test` runs the
 complete regression and demo suite.

 Build the language server:

 ```sh
 make lsp
 python tools/lsp_test.py
 ```

 On a Windows C++17 toolchain that lacks C++17 `<filesystem>`, use a compiler that provides it:

 ```sh
 make lsp CXX="C:/msys64/ucrt64/bin/g++.exe"
 ```

 Build and package the VS Code extension:

 ```sh
 cd vscode-extension
 npm install
 npm run compile
 npm test
 npm run package
 ```

 Install the generated `vscode-extension/babu-lang-0.1.0.vsix` in VS Code. Open a `.babu` file and use the visible Run button, Ctrl+F5, or right-click Run.

The following shows agreed declarations, constants, and output syntax. It does not claim that the current interpreter accepts these declarations:

```babu
padam peru = "Sai";
ankhe vayasu = 21;
baagam CGPA = 7.67;
akshar grade = 'A';

stiram ankhe MAX = 100;
chupi("నమస్కారం");
```

The current parser does not yet support these explicit type declarations or `stiram` as a modifier before a typed declaration. It instead accepts older inferred-declaration syntax. That is legacy implementation behavior, not syntax to preserve: `astiram` must not be supported by the new language, and existing examples and tests using it are to be migrated.

See [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md), [STANDARD_LIBRARY.md](STANDARD_LIBRARY.md), and [DIAGNOSTICS.md](DIAGNOSTICS.md) for the normative V1 contract. Current interpreter behavior is documented in [docs/mvp-syntax.md](docs/mvp-syntax.md).

## Purpose and vision

BABU is intended to be a programming language with its own identity, shaped by Telugu cultural and linguistic sensibilities without sacrificing technical seriousness. The project values:
- approachable design for learners and new developers
- predictable language behavior
- practical developer ergonomics
- maintainable, scalable language evolution
- honest, helpful diagnostics and documentation

## Intended audience

BABU targets a broad range of developers, including:
- beginners learning programming concepts
- developers seeking a readable, expressive language
- experienced engineers evaluating a language with a clear design philosophy

## Design position

BABU’s approved language philosophy is:
1. Balanced design: approachable for beginners while capable of supporting serious software development.
2. Predictability over convenience: consistent, well-defined behavior without surprising implicit behavior.
3. Simplicity with purpose: every feature must justify its complexity.
4. Practical safety: prevent common programming mistakes without unnecessary restrictions.
5. Progressive learning: support incremental learning without requiring beginners to understand every feature.
6. Professional capability: design toward maintainable, testable, and deployable software.
7. Independent identity: develop a coherent language rather than superficially imitating existing languages.
8. Telugu-inspired design: Telugu identity must influence the language's philosophy and developer experience. Its wider cultural expression remains open.
9. Long-term consistency: evaluate new features against established principles.

The approved design boundaries are:
1. One coherent language for beginners and professionals, with consistent underlying rules.
2. Readability matters: programs should be understandable without excessive punctuation or hidden behavior.
3. Explicit semantics: program behavior must follow documented language rules.
4. No feature inflation: Babu does not need every feature found in existing languages.
5. Evolution with compatibility in mind: future changes should consider existing programs and migration costs.
6. Implementation-independent design: specify language behavior independently of compiler internals wherever practical.
7. Telugu identity without premature assumptions: develop a deliberate Telugu-inspired identity without prematurely deciding how it must appear in syntax or vocabulary.

These principles and boundaries are the approved design foundation for BABU. Beyond the specifically agreed declaration types and keywords, detailed grammar, type rules, memory management, runtime architecture, and execution backend remain unresolved.

## Repository documentation

- [AGENTS.md](AGENTS.md) — persistent instructions for future AI coding agents
- [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md) — normative Version 1 language contract
- [STANDARD_LIBRARY.md](STANDARD_LIBRARY.md) — normative Version 1 built-ins
- [DIAGNOSTICS.md](DIAGNOSTICS.md) — normative diagnostics
- [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md) — project context
- [docs/roadmap.md](docs/roadmap.md) — historical roadmap
- [docs/mvp-syntax.md](docs/mvp-syntax.md) — legacy implementation-only MVP syntax
- [docs/decisions.md](docs/decisions.md) — historical and current decision record
- [docs/vision.md](docs/vision.md) — project philosophy and vision

## Design status

The agreed language specification, roadmap and project context are:

- [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md)
- [STANDARD_LIBRARY.md](STANDARD_LIBRARY.md)
- [DIAGNOSTICS.md](DIAGNOSTICS.md)
- [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md)

Other documents may contain historical context or implementation-only details. In a conflict, the canonical documentation above should govern unless it is explicitly revised.

## Notes

- The sample program in [examples/hello.babu](examples/hello.babu) demonstrates MVP behavior and is not a normative language specification.
- Syntax beyond the decisions recorded in `LANGUAGE_SPEC.md` remains subject to explicit maintainer review.
- This project is experimental and should not be treated as production-ready software.

## Copyright & License

Copyright (c) 2027 Kashetty Sai Kiran. All Rights Reserved.

Unauthorized copying, modification, distribution, or use of this software, via any medium, is strictly prohibited without prior written permission from the author.
For inquiries, contact: ksaikirank2004@gmail.com
LinkedIn: https://www.linkedin.com/in/ksaikiran2004
