# Decisions

## Canonical redirect

For the current agreed syntax and status, read [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md). For roadmap and project context, read [ROADMAP.md](ROADMAP.md) and [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md).

## Newly agreed variable and constant decisions

- Ordinary variable declarations require explicit data types.
- `ankhe` means integer.
- `akshar` means character.
- `padam` means string/text.
- `bagam` means decimal/floating-point.
- Variables are mutable by default.
- `stiram` is a modifier for immutable constants.
- All keywords and identifiers use Latin-script transliteration or ordinary Latin identifiers.
- Telugu script is supported in Unicode strings and output, but is not required for keywords or identifiers.
- The new language syntax must not recognize or support `astiram`; existing examples and tests using it are to be migrated rather than preserved through compatibility.
- `kriya`, `pampu`, and `chupi` remain the existing function, return and output keywords.

This document distinguishes between established project decisions, proposed working principles, and unresolved design questions.

## Established decisions

### D-001
Language Name: Babu

### D-002
Tagline: Telugu vaari computer bhasha

### D-003
Implementation Language: C++

### D-004
Development Environment: GitHub Codespaces

### D-005
Project Type: Programming Language

### D-006
Execution Strategy: An earlier project note said “Compiler First”; the current implementation is an interpreter MVP. The target execution/backend strategy remains unresolved.

### D-007
Syntax Direction: Follow Python as closely as practical for readability and simplicity, with code blocks delimited by curly braces (`{}`) rather than indentation and ordinary statements terminated by semicolons (`;`).

### D-008
The language is statically typed, and variable declarations require explicit types: `ankhe`, `akshar`, `padam`, and `bagam`. Type inference beyond those explicit declaration types remains unresolved.

### D-009
Variable Mutability: Variables are mutable by default.

### D-010
Constants: Constants will be supported from the first version and use binding immutability: a constant cannot be reassigned after initialization, but an object or collection referenced by it may still be mutable. Deep immutability is not part of this decision and remains a possible future design topic.

### D-011
`stiram` is used exclusively as a modifier for immutable constants. The agreed declaration forms are recorded in [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md).

## Archived primitive-type proposals (superseded where they conflict)

The following recommendations are historical proposals and do not override the agreed types in [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md).

- Initial numeric categories: integer and floating-point; recommend arbitrary-precision integers by default and one standard floating-point type initially.
- Include built-in text and boolean types; text supports Unicode, including Telugu.
- The earlier proposal to omit a separate character type is superseded by agreed `akshar`.
- Recommend Unicode code-point-based string indexing initially.
- Defer optional types until the core type system is stable.
- Compile-time type inference is not an approved requirement.

## Approved language philosophy

The following principles are now approved for Babu:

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

## Remaining syntax and type-system questions

The explicit declaration types and listed keyword meanings are agreed. Function grammar, additional keywords, detailed type rules, and full statement/block behavior remain open. See [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md) for unresolved topics.

## Pending decisions

The following areas remain unresolved and must be decided deliberately before implementing their corresponding features:

- Further design decisions beyond the approved language philosophy and boundaries
- Keywords and reserved words
- Primitive-type recommendations and detailed type-system rules
- Scope and name-resolution rules
- Memory model and runtime assumptions
- Compiler architecture and intermediate representation strategy
- Diagnostics and error-reporting design
- Standard library strategy
- Module and package system
- Testing and conformance strategy
- Build and release process
- Cross-platform support expectations
- Security considerations and sandboxing requirements
- Editor, formatter, and language-server tooling strategy

## Important note

The implementation is currently an interpreter MVP. The target compiler/interpreter strategy, backend, and runtime model remain undecided.