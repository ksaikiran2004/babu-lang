# BABU Language Specification

## Status

This document records the agreed and unresolved language decisions. It is the current specification authority for future implementation work.

It distinguishes:

1. **AGREED** — approved project decision
2. **IMPLEMENTED** — present in the current C++17 MVP
3. **UNRESOLVED** — requires an explicit future decision
4. **ROADMAP** — planned, not implemented

## Purpose

BABU is a Telugu-inspired programming language. Keywords and identifiers use Latin-script transliteration or ordinary Latin identifiers so that users can type using a standard English keyboard. Strings and output preserve Unicode, including Telugu text.

BABU is not a direct translation of another language and is not intended to become a novelty language.

## Current implementation boundary

The repository currently has an experimental C++17 interpreter MVP. It has a lexer, parser, direct evaluator, basic values, variable handling, arithmetic, output, and limited function support.

The current MVP is **not** a compiler, standalone runtime, package manager, standard distribution, language server, editor extension, or complete development environment.

## Agreed syntax

### General syntax

- Ordinary statements end with semicolons (`;`).
- Code blocks use curly braces (`{}`).
- Keywords, type names, identifiers, and function names use Latin script.
- Telugu script is supported in Unicode string literals and output, but is not required for language keywords or identifiers.

These general rules are consistent with the existing implementation and remain the agreed baseline.

The language is intended to be statically typed. Every variable declaration must explicitly name its data type; compile-time inference must not replace the required declaration type. Other type inference and detailed checking rules remain unresolved.

### Variable declarations

Every ordinary variable declaration requires an explicit data type.

```babu
padam peru = "Sai";
ankhe vayasu = 21;
bagam CGPA = 7.67;
akshar grade = 'A';
```

Variable declarations are mutable by default.

### Agreed data types

| BABU type | Meaning | Current MVP implementation | Final status |
|---|---|---|---|
| `ankhe` | Integer | Similar to the internal 64-bit integer value | AGREED name; exact range remains unresolved |
| `akshar` | Character | Not implemented | AGREED proposed type |
| `padam` | String/text | String support exists | AGREED name; Unicode semantics remain unresolved |
| `bagam` | Decimal/floating-point | Similar to C++ `double` | AGREED name; precision and exceptional values remain unresolved |

`ankhe`, `akshar`, `padam`, and `bagam` replace the old `astiram`/`stiram` ordinary declaration model.

The new language syntax must not recognize or support `astiram`. Existing examples and tests using it must eventually be migrated, not kept working through a compatibility mode.

### Constants

Use `stiram` as a modifier placed before the complete declaration.

```babu
stiram ankhe MAX = 100;
stiram padam peru = "Sai";
```

Constants are immutable bindings. The exact behavior for mutable collection or object values remains unresolved until collection semantics are defined.

### Existing approved keywords

| Keyword | Meaning | Implementation status |
|---|---|---|
| `kriya` | Function declaration | IMPLEMENTED in the MVP, but parameter and return syntax remain MVP-level choices |
| `pampu` | Return a value from a function | IMPLEMENTED in the MVP |
| `chupi` | Output values | IMPLEMENTED in the MVP |
| `stiram` | Constant modifier before an explicitly typed declaration | The current parser accepts a legacy inferred constant form only; the agreed modifier form is NOT IMPLEMENTED |

The current parser accepts the English aliases `fun` and `return` and inferred variable declarations. Those are implementation behavior only, not approved syntax or compatibility requirements. The new BABU syntax must not support `astiram`; existing examples and tests using it must eventually be migrated rather than preserved as a compatibility mode.

### Functions

The following resembles current MVP function syntax but is illustrative only; function parameter and return grammar is unresolved and this is not approved syntax:

```babu
kriya add(left: integer, right: integer) -> integer {
    pampu left + right;
}
```

The approved keyword intents are `kriya` for functions and `pampu` for returning values. Exact parameter syntax, type names, return syntax, overloading, recursion semantics, closures, and function values remain unresolved. The example uses current parser spellings and must not be treated as normative.

### Strings and Unicode

- String literals should support UTF-8 and Unicode text.
- Telugu text can appear inside string literals.
- Existing Telugu text inside output can be demonstrated as a string, for example:

```babu
chupi("నమస్కారం బాబు");
```

- Unicode identifier support is not agreed.
- String indexing, grapheme behavior, normalization, equality, and escape rules are unresolved.
- It is unresolved whether indexing and length use bytes, Unicode code points, or grapheme clusters.

### Arithmetic

The existing interpreter implements integer and floating-point arithmetic with `+`, `-`, `*`, `/`, `%`, unary `-`, and parentheses. String `+` concatenates strings.

Exact numeric conversions, overflow behavior, arbitrary precision, division semantics, operator precedence, and floating-point exceptional-value behavior remain unresolved.

Boolean values and logical operations are not implemented; their types, keywords, operators, and conversion rules remain unresolved. Optional values are also unresolved.

### Conditions

NOT IMPLEMENTED. Keyword and syntax choices require explicit approval.

### Loops

NOT IMPLEMENTED. Loop keywords and semantics require explicit approval.

### Collections

NOT IMPLEMENTED. Collection kinds, literals, mutability, indexing, and iteration remain unresolved.

### Comments

NOT IMPLEMENTED. Comment syntax remains unresolved.

### Input

NOT IMPLEMENTED. Input API and standard library ownership remain unresolved.

### Modules and classes

NOT IMPLEMENTED. Module/package and class/object semantics remain unresolved.

### Error handling

The current MVP returns filename, line, column, and a human-readable error for lexer and evaluator errors.

A final exception, result, recovery, warning, and diagnostic format remains unresolved. Future implementations should preserve useful source locations and actionable messages.

## Identifier rules

- Identifiers use ordinary Latin letters, digits, and underscores in the MVP implementation.
- Telugu script is not required for identifiers.
- Unicode Latin names may be considered later, but are not agreed for MVP implementation.
- Reserved keywords must be listed in one centralized source of truth before future parser expansion.

## Scope and type semantics

Variables are mutable by default. Reassignment should preserve a stable type.

The following remain unresolved:

- exact compatibility and conversion rules
- block and function scope
- declaration ordering and forward declarations
- shadowing rules
- initialization requirements
- constant-initializer compile-time requirements
- deep versus binding immutability
- lifetime and garbage collection
- whether values are copied or referenced

## Implementation status summary

### Implemented in the current MVP (not necessarily the approved syntax)

- C++17 direct interpreter MVP
- Lexer and parser/evaluator in `src/main.cpp`
- integer, floating-point, and string literals
- inferred mutable variables and constants using the current legacy declaration forms
- arithmetic and string concatenation
- `kriya`, `pampu`, `chupi`
- limited function argument and return checking
- UTF-8 strings
- source line and column diagnostics
- CLI execution of one source file

### Agreed but not implemented

- explicit variable declaration types `ankhe`, `akshar`, `padam`, `bagam`
- character and decimal semantics as final language types
- `stiram` as a modifier in explicit-type declarations
- fully specified Unicode text behavior

The current parser does not implement the agreed explicit-type declarations or modifier placement. Its acceptance of `astiram` is a mismatch to be removed, not a legacy mode to maintain.

### Missing

- conditions and loops
- collections
- comments
- input
- standard library
- modules and imports
- classes and objects
- AST and separate semantic analysis
- intermediate representation
- compiler backend
- runtime distribution
- package/project tooling
- editor and language-server tooling

## Change control

This specification and `AGENTS.md` govern future BABU syntax decisions. If implementation and specification differ, document the mismatch clearly; do not present implementation behavior as approved syntax or preserve `astiram` support.
