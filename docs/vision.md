# Vision

> The canonical project context is [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md), and the canonical syntax is [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md).

## Why BABU?

Babu is an experimental programming language created from a Telugu perspective. The project exists to explore a language with its own identity, clear design intent, and practical value for modern software development.

BABU should make programming accessible through familiar Telugu terminology while remaining practical to type with a standard English keyboard. It aims to support meaningful projects, independent distribution, a runtime, standard library, CLI, editor tooling, AI coding assistants, and eventually BABU Studio.

The immediate priority is a reliable Telugu implementation. BABU Studio and additional regional-language support are later phases.

The goal is not to translate existing programming languages into Telugu, nor to imitate Python, Java, C++, or any other language with superficial changes. BABU aspires to be a coherent language with its own philosophy, strengths, and design constraints.

## Goals

- Build a language with a clear and independent identity
- Balance readability and developer ergonomics with technical seriousness
- Support both beginners and experienced developers
- Favor clear, predictable behavior over ad hoc convenience
- Provide helpful diagnostics and documentation
- Establish a maintainable design foundation before implementation work expands

## Non-Goals

- Replacing established programming languages outright
- Blindly translating English-language keywords or concepts into Telugu
- Becoming a joke language or novelty project
- Copying an existing language with minor cosmetic changes

## Approved language philosophy

The following principles are now recorded as the approved language philosophy for Babu:

1. Balanced design: approachable for beginners while capable of supporting serious software development.
2. Predictability over convenience: consistent, well-defined behavior without surprising implicit behavior.
3. Simplicity with purpose: every feature must justify its complexity.
4. Practical safety: prevent common programming mistakes without unnecessary restrictions.
5. Progressive learning: support incremental learning without requiring beginners to understand every feature.
6. Professional capability: design toward maintainable, testable, and deployable software.
7. Independent identity: develop a coherent language rather than superficially imitating existing languages.
8. Telugu-inspired design: Telugu identity must influence the language's philosophy and developer experience. Its specific expression remains undecided.
9. Long-term consistency: evaluate new features against established principles.

## Approved design boundaries

The following boundaries are also approved for Babu:

1. One coherent language for beginners and professionals, with consistent underlying rules.
2. Readability matters: programs should be understandable without excessive punctuation or hidden behavior.
3. Explicit semantics: program behavior must follow documented language rules.
4. No feature inflation: Babu does not need every feature found in existing languages.
5. Evolution with compatibility in mind: future changes should consider existing programs and migration costs.
6. Implementation-independent design: specify language behavior independently of compiler internals wherever practical.
7. Telugu identity without premature assumptions: develop a deliberate Telugu-inspired identity without prematurely deciding how it must appear in syntax or vocabulary.

These principles and boundaries are the project’s approved design foundation. Explicit declaration types and the `stiram` constant modifier are also agreed in [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md). Other grammar, detailed type semantics, memory management, runtime architecture, and execution backend decisions remain unresolved.

BABU keywords and identifiers use Latin-script transliteration or ordinary Latin identifiers; Telugu text is supported in Unicode strings and output.

## Current status

BABU currently has an experimental C++17 interpreter MVP with lexer, parser/evaluator, basic values, arithmetic, output and limited function support. It is not yet a complete language, standalone runtime or compiler.

Several syntax and architecture decisions remain unresolved, but the explicit Telugu-transliterated declaration syntax is now agreed: `ankhe`, `akshar`, `padam`, `bagam`, and `stiram` as a constant modifier.
