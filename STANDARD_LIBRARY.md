# BABU-LANG Standard Library
**Version:** 1.0
**Status:** Normative for Version 1

## 1. General rules

The Version 1 standard library is intentionally small and deterministic. Built-ins are globally available and do not require imports. Built-in names are reserved and cannot be redeclared.

All signatures below use the language types and function syntax defined in `LANGUAGE_SPEC.md`. Built-in diagnostics are defined in `DIAGNOSTICS.md`.

## 2. Output

### `chupi`

```babu
chupi(value1, value2, ...);
```

- Accepts zero or more printable values.
- Supported types: `nijama`, `ankhe`, `baagam`, `pedda_baagam`, `akshar`, `padam`.
- Prints arguments in order, separated by exactly one ASCII space.
- Always appends one newline.
- Zero arguments prints one newline.
- `nijam` and `abaddham` are the exact boolean spellings.
- Numeric formatting must be locale-independent. Decimal separator is `.`.
- `chupi` is a statement-like built-in and returns `khaali`.

Examples:

```babu
chupi("Sai", 21);
chupi(nijam);
chupi();
```

## 3. Input

### `read_line`

```babu
kriya read_line() -> padam
```

Reads one line from standard input, excluding the line-ending characters. It returns an empty `padam` for an empty line. If end-of-file occurs before any character is read, Version 1 raises BL7006. Input must be valid UTF-8.

Example:

```babu
padam name = read_line();
chupi("Hello", name);
```

## 4. Explicit conversion functions

### `to_ankhe`

```babu
kriya to_ankhe(padam value) -> ankhe
```

Parses a complete base-10 signed integer string. Leading and trailing ASCII whitespace are ignored. A leading `+` or `-` is permitted. Underscores are not permitted in conversion input. The entire remaining string must be consumed. Out-of-range or malformed input raises BL7004.

### `to_baagam`

```babu
kriya to_baagam(padam value) -> baagam
```

Parses a complete decimal floating-point string. Leading and trailing ASCII whitespace are ignored. A leading sign is permitted. The decimal separator is `.`. The entire remaining string must be consumed. Malformed input raises BL7005. The result is rounded to IEEE-754 binary32.

### `to_pedda_baagam`

```babu
kriya to_pedda_baagam(padam value) -> pedda_baagam
```

Parses a complete decimal floating-point string using IEEE-754 binary64. The same whitespace and syntax rules as `to_baagam` apply. Malformed input raises BL7005.

### `to_padam`

```babu
to_padam(value) -> padam

`to_padam` is a built-in intrinsic, not a user-declared overloaded function. It accepts one value whose type is `ankhe`, `baagam`, `pedda_baagam`, `nijama`, or `akshar`. Any other argument type is rejected with BL4015.
```

Returns the canonical printable representation of the value. `nijama` becomes `nijam` or `abaddham`. Numeric output is locale-independent. Floating-point output must be sufficient to round-trip to the same value.

## 5. String functions

### `length`

```babu
kriya length(padam value) -> ankhe
```

Returns the number of Unicode scalar values in the string, not its UTF-8 byte count.

### `substring`

```babu
kriya substring(padam value, ankhe start, ankhe count) -> padam
```

Returns `count` Unicode scalar values beginning at zero-based `start`. `start` must be between zero and `length(value)` inclusive; `count` must be non-negative; the selected range must not exceed the string length. Invalid ranges raise BL6003.

### `contains`

```babu
kriya contains(padam value, padam search) -> nijama
```

Returns whether `search` occurs as an exact UTF-8 scalar sequence within `value`. No normalization or locale-sensitive matching is performed.

## 6. Array operations

Arrays support the `.length` property and indexed access as defined in the language specification. Version 1 does not provide a general collection module or mutating array methods.

## 7. Built-in namespace and naming

Version 1 built-ins are global:
- `chupi`
- `read_line`
- `to_ankhe`
- `to_baagam`
- `to_pedda_baagam`
- `to_padam`
- `length`
- `substring`
- `contains`

The names above are reserved in the global scope. A user function or location cannot use the same name.

## 8. Error behaviour

| Function | Failure |
|---|---|
| `read_line` | BL7006 on input failure or EOF before a line |
| `to_ankhe` | BL7004 on invalid or out-of-range input |
| `to_baagam` | BL7005 on invalid input |
| `to_pedda_baagam` | BL7005 on invalid input |
| `substring` | BL6003 on invalid range |
| `chupi` | BL7007 if output fails |

## 9. Version 1 exclusions

No file-writing API, networking, date/time, random-number, process, operating-system, threading, graphics, or package-management API is part of the Version 1 standard library. These may be introduced through separately versioned library specifications.
