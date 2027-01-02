# BABU-Lang — Telugu vaari computer bhasha

BABU-Lang is a Telugu-inspired programming language invented and developed by **Kashetty Sai Kiran**, alongside his co-creators from **Team Silly Snippets**: **Vakacharla Gayathri Prasad Baba, Yelakonda Ram Suhas, Charugundla Nithya Santhoshini, and Muskaan Hameed**. The project aims to bring Telugu-inspired syntax into modern programming while supporting contemporary development capabilities.It is a programming language designed to make programming more accessible through familiar Telugu terminology expressed in Latin-script transliteration. The long-term goal is a complete, usable language with its own runtime, standard library, CLI, editor tools, AI-friendly documentation, and eventually BABU-Lang Studio. The project is intentionally not a direct Telugu translation of Python, Java, C++, or any other language. Instead, it aims to develop a coherent language philosophy and direction that can serve both beginners and professional developers.

## Current status

BABU-Lang V1 implementation milestone is complete. The repository now contains a C++17 interpreter with the core Version 1 language implementation, SDL3 native graphics runtime, C++ JSON-RPC language server, and VS Code extension.

The current interpreter implements:

- V1 explicit typed declarations and `stiram` constants
- V1 primitive types: `nijama`, `ankhe`, `baagam`, `pedda_baagam`, `akshar`, `padam`, and `khaali`
- V1 literals, arithmetic, comparisons, boolean logic, assignment, arrays and array aliasing
- `aite`, `kakapothe`, `unnanta_varaku`, `cheyi`, `prati`, `ennuko`, `aapu`, and `konasaagu`
- `kriya` functions, parameters, exact argument types, `ivvu`, recursion, scope and no-shadowing rules
- UTF-8 source strings, Unicode scalar indexing, escapes and exact source locations
- `chupi`, `read_line`, conversions, string functions and array length/index behavior
- exact Telugu diagnostics from [DIAGNOSTICS.md](DIAGNOSTICS.md)
- `babu run`, `babu check`, `babu --version`, and `babu --help`
- native SDL3 functions for window creation, frame updates, keyboard input, clearing, rectangles, debug text and presentation
- LSP completion, hover, go-to-definition and diagnostics
- VS Code `.babu` recognition, syntax highlighting, Run command, Ctrl+F5, context-menu Run and file icon
- Temple Escape showcase game using BABU-Lang logic and SDL3 native functions

The authoritative normative Version 1 contract is [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md), with [STANDARD_LIBRARY.md](STANDARD_LIBRARY.md) and [DIAGNOSTICS.md](DIAGNOSTICS.md) governing built-ins and diagnostics.

The current C++ interpreter is a direct evaluator rather than a complete compiler or formal AST/semantic-analysis pipeline. `babu check` uses validation-only evaluation rather than a separate semantic-analysis pass. The project is also not a standalone BABU-Lang distribution or production-ready compiler. These are current implementation boundaries, not missing V1 control-flow or type-system features.

Future work includes a formal AST/semantic-analysis architecture, standalone runtime/compiler distribution, modules/classes, BABU-Lang Studio, and regional-language expansion.

## Build and run V1

The current build requires a C++17 compiler, GNU Make, SDL3 development files and `pkg-config`. On Windows, the supported toolchain is MSYS2 UCRT64 with SDL3 installed through UCRT64.

From the repository root:

```sh
make
./babu run examples/greeting.babu
./babu run examples/addition.babu
./babu check games/temple_escape.babu
make test
```

`make` builds the `babu` executable. `babu run <file.babu>` validates and executes a program. `babu check <file.babu>` validates without executing program behavior. `make test` runs the complete interpreter, lexer, check-side-effect and demo suite.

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

The following is valid V1 syntax:

```babu
padam peru = "Sai";
ankhe vayasu = 21;
baagam CGPA = 7.67;
akshar grade = 'A';

stiram ankhe MAX = 100;
chupi("నమస్కారం");
```

See [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md), [STANDARD_LIBRARY.md](STANDARD_LIBRARY.md), and [DIAGNOSTICS.md](DIAGNOSTICS.md) for the normative V1 contract. [docs/mvp-syntax.md](docs/mvp-syntax.md) records historical MVP behavior only and is not normative.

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

These principles and boundaries are the approved design foundation for BABU. Version 1 grammar, types, control flow, functions, arrays, standard library and diagnostics are defined by the root normative documents above. Future-version features remain subject to explicit language-version decisions.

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

- [examples/greeting.babu](examples/greeting.babu) and [examples/addition.babu](examples/addition.babu) demonstrate V1 programs.
- [games/temple_escape.babu](games/temple_escape.babu) demonstrates playable SDL3 graphics, keyboard input, game state and win/lose behavior in BABU-Lang.
- The current interpreter is a direct evaluator and is not a production-ready compiler or standalone runtime.

## Copyright & License

Copyright (c) 2027 Kashetty Sai Kiran. All Rights Reserved.

Unauthorized copying, modification, distribution, or use of this software, via any medium, is strictly prohibited without prior written permission from the author.
For inquiries, contact: ksaikirank2004@gmail.com
LinkedIn: https://www.linkedin.com/in/ksaikiran2004
