# BABU-LANG Project Context

## Identity
BABU-LANG is a statically typed, Telugu-keyword programming language. The goal is a serious general-purpose language with a familiar syntax and Telugu-derived vocabulary.

## Repository
- Repository: https://github.com/ksaikiran2004/babu-lang.git
- Local project path previously used: `C:\Users\kshan\OneDrive\Desktop\sahAI\babu-lang-main`
- Current implementation baseline: experimental C++17 interpreter/MVP. Do not describe it as a production compiler.

## Source-of-truth documents
1. `docs/LANGUAGE_SPEC.md` — syntax, types, semantics, grammar, CLI contract.
2. `docs/DIAGNOSTICS.md` — stable diagnostic catalogue and exact Telugu messages.
3. `docs/STANDARD_LIBRARY.md` — Version 1 built-ins and signatures.
4. `AGENTS.md` — implementation-agent boundaries and repository safety.

These documents are normative. Implementation must conform to them. Copilot is responsible for C++ engineering, not for inventing language behaviour.

## Key terminology and keyword decisions
- `స్థానం` is the Telugu term used in user-facing diagnostics for a variable/storage location.
- `stiram` marks an immutable location.
- `kriya` declares a function.
- `ivvu` returns from a function.
- `pampu` is reserved for export in future module support.
- `chupi` writes output.
- `nijama` is boolean; `nijam` and `abaddham` are boolean literals.
- `ankhe`, `baagam`, `pedda_baagam`, `akshar`, `padam`, and `khaali` are Version 1 types.

## Version 1 boundaries
Version 1 includes primitive types, variables, expressions, arrays, functions, control flow, standard input/output, and explicit conversions. Classes, structs, templates, exceptions, coroutines, modules, raw pointers, and operator overloading are reserved for later versions.

## Implementation architecture
Keep source management, lexing, parsing, AST, semantic analysis, runtime, diagnostics, standard library, and CLI separated. The existing code may be an interpreter; do not introduce a compiler backend merely to satisfy terminology. Preserve compatibility where possible and make incremental, tested changes.

The current C++ interpreter uses a direct evaluator. `babu check` uses validation-only evaluation rather than a dedicated semantic-analysis pass. It validates source and native argument values without executing output, interactive input, SDL window creation, event polling, or game input.

## SDL3 text rendering
The native `draw_text` host function currently uses `SDL_RenderDebugText`, which renders with SDL's debug font. It does not provide full Unicode or UTF-8 text rendering. Telugu text and other Unicode text must not be described as fully supported by this host function.

## Quality requirements
- Exact Telugu diagnostics and stable codes.
- Deterministic evaluation and diagnostic ordering.
- UTF-8 source and string handling.
- Bounds-checked arrays and checked integer arithmetic.
- Tests for valid programs, invalid programs, runtime failures, and CLI behaviour.
- No undocumented language extensions.
