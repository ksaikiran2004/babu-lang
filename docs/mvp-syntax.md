# Current Interpreter Syntax Snapshot (Non-Normative)

This document records selected syntax accepted by the current C++17 interpreter MVP. It is implementation evidence only, not the approved BABU syntax. The canonical rules are in [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md); project direction is in [ROADMAP.md](ROADMAP.md) and [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md).

## Important mismatch

The approved language requires explicit types `ankhe`, `akshar`, `padam`, and `bagam`. `stiram` is exclusively a modifier for a typed constant declaration. The current parser does not yet accept those declaration forms.

The current parser does accept `astiram`, inferred declarations, and `stiram name = value;`. These are implementation behavior only. **The new language syntax must not support `astiram`, and it must not be retained as a compatibility mode.** Existing examples and tests using these forms must eventually be migrated.

## Examples of current behavior

The following code demonstrates parser behavior today; it is not normative future syntax:

```babu
astiram count = 2 + 3 * 4;
count = count + 1;
chupi(count);

stiram greeting = "Namaste Hyderabad";
chupi(greeting);
```

The current parser also accepts function declarations using the MVP forms below. Parameter type names and this grammar are not the agreed future function syntax:

```babu
kriya add(left: integer, right: integer) -> integer {
    pampu left + right;
}

chupi(add(2, 3));
```

## Current MVP behavior

- `chupi(...)` prints values and inserts a newline after each output statement. Multiple comma-separated values print consecutively.
- `astiram name = expression;` currently creates a mutable variable with an inferred internal type. This syntax is rejected by the agreed design and is to be removed.
- `stiram name = expression;` currently creates an inferred constant; it is not the approved typed modifier form.
- `kriya` declares a function. The MVP accepts `name: integer` parameter annotations and `-> integer`-style return annotations; `integer`, `float`, and `string` are MVP type labels, not the agreed BABU type names.
- `pampu expression;` returns from a function. `fun` and `return` are also currently accepted aliases, not approved syntax.
- Unannotated nonrecursive functions may have their return type inferred by the implementation. Recursive calls require an explicit MVP return annotation. There are no conditions or loops, so a recursive function cannot express a base case.
- Function calls check argument count and types. Function environments are based on variables captured when the declaration is processed; local assignments do not update the caller environment.
- Values are signed 64-bit integers, floating-point numbers, and UTF-8 strings. Supported arithmetic includes `+`, `-`, `*`, `/`, `%`, unary `-`, and parentheses. String `+` concatenates strings.
- Integer overflow, division by zero, undefined variables, and type mismatches produce errors.
- Braces group statements but do not add scope or control flow. Ordinary statements require semicolons.
- Strings preserve UTF-8 bytes and accept `\n`, `\r`, `\t`, `\\`, and `\"` escapes.

The MVP interprets source directly. It has no separate compile-only phase, AST, native-code compiler, or standardized runtime.
