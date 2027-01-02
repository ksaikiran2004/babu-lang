# BABU-LANG Language Specification
**Version:** 1.0 (normative design baseline)
**Status:** Authoritative language-design document
**Implementation target:** C++17 implementation; the language semantics are independent of the implementation language.

## 1. Purpose and conformance

BABU-LANG is a general-purpose, statically typed programming language with Telugu-derived keywords and a familiar, readable syntax. It is designed to make programming concepts accessible without reducing the language to a toy or a line-by-line translation of C++.

This document defines the language. Implementation details MUST follow this specification; the implementation MUST NOT silently redefine language behaviour.

A Version 1 conforming implementation MUST:
- tokenize and parse the grammar in this document;
- enforce static types and lexical scope;
- produce the exact diagnostics defined in `DIAGNOSTICS.md`;
- implement the built-ins in `STANDARD_LIBRARY.md`;
- provide deterministic CLI behaviour;
- reject unsupported constructs with a Telugu diagnostic rather than silently interpreting them differently.

## 2. Core design decisions

| Concern | Version 1 rule |
|---|---|
| Typing | Static and explicit |
| Blocks | `{` and `}` |
| Indentation | Not syntactically significant |
| Statement ending | `;` required |
| Scope | Lexical block scope |
| Mutability | Mutable by default; `stiram` is immutable |
| Implicit truthiness | Not supported |
| Implicit numeric conversion | Not supported |
| Strings | UTF-8 |
| Character | One Unicode scalar value |
| Arrays | Homogeneous, dynamically sized, bounds checked |
| Functions | Named functions with declared parameter and return types |
| Memory | Managed language values; no raw pointer operations in Version 1 |
| Exceptions/classes/templates/modules | Reserved vocabulary; not part of Version 1 grammar |

## 3. Source files and encoding

- Source files MUST be valid UTF-8.
- An optional UTF-8 BOM may be accepted and ignored.
- Line endings may be LF or CRLF.
- Identifiers are ASCII in Version 1: letters or `_` first, followed by letters, digits, or `_`.
- Identifiers are case-sensitive.
- A source file is a sequence of declarations and statements.
- `//` begins a line comment.
- `/* ... */` begins and ends a block comment. Nested block comments are not supported.
- Comments do not nest.
- Whitespace separates tokens but does not define blocks.

## 4. Lexical grammar

### 4.1 Identifiers

```ebnf
identifier = letter , { letter | digit | "_" } ;
letter     = "A"…"Z" | "a"…"z" | "_" ;
digit      = "0"…"9" ;
```

A keyword cannot be used as an identifier. Keywords are case-sensitive and must be written exactly as listed in Section 6.

### 4.2 Literals

```ebnf
integer-literal = digit , { digit | "_" } ;
float-literal   = digit , { digit | "_" } , "." , digit , { digit | "_" } ;
boolean-literal = "nijam" | "abaddham" ;
null-literal    = "sunyam" ;
string-literal  = '"' , { string-character | escape-sequence } , '"' ;
char-literal    = "'" , ( unicode-scalar | escape-sequence ) , "'" ;
```

Numeric underscores are permitted only between digits. Exponent notation is not part of Version 1. A decimal point requires at least one digit on both sides. Integer literals are interpreted as `ankhe`; decimal literals are interpreted as `pedda_baagam` unless explicitly declared/converted.

Escape sequences:
- `\\` backslash
- `\"` double quote
- `\'` single quote
- `\n` newline
- `\r` carriage return
- `\t` tab
- `\0` null character
- `\u{HEX}` Unicode scalar value, 1–6 hexadecimal digits

A Unicode escape MUST identify a valid Unicode scalar value. Surrogate code points and values above U+10FFFF are invalid.

## 5. Types and values

### 5.1 Primitive types

| Type | Meaning | Representation/semantics |
|---|---|---|
| `nijama` | Boolean | Exactly `nijam` or `abaddham` |
| `ankhe` | Integer | Signed 64-bit two's-complement integer |
| `baagam` | Single-precision decimal | IEEE-754 binary32 |
| `pedda_baagam` | Double-precision decimal | IEEE-754 binary64 |
| `akshar` | Character | Exactly one Unicode scalar value |
| `padam` | String | UTF-8 sequence of Unicode scalar values |
| `khaali` | No value | Function return type only |

`akshar8`, `akshar16`, `akshar32`, `pedda_akshar`, `chinna`, `pedda`, `gurtu`, and `gurtu_leni` are reserved vocabulary for future integer/character-width extensions. They are not Version 1 types or modifiers and MUST be rejected as unsupported type syntax.

### 5.2 Integer semantics

- `ankhe` range is −9,223,372,036,854,775,808 through 9,223,372,036,854,775,807.
- Integer arithmetic is checked. Overflow raises BL6002; wrapping is not permitted.
- Integer division truncates toward zero.
- Integer remainder has the sign of the dividend.
- Division or remainder by zero raises BL6001.
- Unary negation of the minimum integer is overflow and raises BL6002.

### 5.3 Floating-point semantics

`baagam` and `pedda_baagam` use IEEE-754 binary32 and binary64 respectively. Their arithmetic follows IEEE-754. A conforming implementation must not silently change precision. If a runtime operation produces a non-finite value and the operation is rejected by the implementation's documented numeric policy, it raises BL6005. The implementation must document whether NaN and infinities are permitted; Version 1 default is to permit IEEE-754 values but comparisons follow IEEE-754 rules.

### 5.4 String and character semantics

- `padam` stores valid UTF-8.
- `akshar` represents one Unicode scalar value, not one byte or one UTF-16 code unit.
- `padam.length` returns the number of Unicode scalar values.
- `padam[i]` returns the character at zero-based scalar index `i`.
- Indexing outside `[0, length)` raises BL6003.
- String concatenation uses `+` with two `padam` operands.
- String equality compares Unicode scalar sequences exactly. No implicit Unicode normalization is performed.
- Version 1 does not define string slicing or mutable string indexing.

### 5.5 Arrays

Array syntax is `type[]`. Example: `ankhe[]`.
- Arrays are homogeneous and dynamically sized.
- Array literals use `[value, value, ...]`.
- All elements must have exactly the same type.
- Empty array literals require an explicit contextual element type, e.g. `ankhe[] values = [];`.
- Indexing is zero-based.
- `.length` returns the element count as `ankhe`.
- Indexing is bounds checked.
- Assignment to an array element is allowed when the array location is mutable.
- Arrays are reference-like managed values. Assigning an array copies the array reference; changes to elements are visible through aliases. Rebinding one array location does not rebind another location.
- Passing an array to a function passes the managed array value (reference semantics).
- The implementation must manage array lifetime automatically; source programs do not manually allocate or free memory.

## 6. Keyword registry

### 6.1 Version 1 active keywords

| Keyword | Meaning |
|---|---|
| `nijama` | Boolean type |
| `ankhe` | Integer type |
| `baagam` | Single-precision floating type |
| `pedda_baagam` | Double-precision floating type |
| `akshar` | Character type |
| `padam` | String type |
| `khaali` | No-value return type |
| `nijam` | Boolean true |
| `abaddham` | Boolean false |
| `sunyam` | Null literal; reserved and rejected outside a future nullable/reference context |
| `stiram` | Immutable location modifier |
| `aite` | If |
| `kakapothe` | Else |
| `unnanta_varaku` | While |
| `cheyi` | Do |
| `prati` | For |
| `aapu` | Break |
| `konasaagu` | Continue |
| `ennuko` | Switch |
| `sandarbham` | Case |
| `saadharanam` | Default |
| `kriya` | Function declaration |
| `ivvu` | Return |
| `chupi` | Standard output |
| `pampu` | Export keyword, reserved for module support; not a return keyword |

### 6.2 Reserved vocabulary not active in Version 1

The following words are reserved so future versions can introduce them without breaking existing programs. A Version 1 implementation MUST reject their use with BL2020 when they appear as unsupported language constructs.

- Type and declaration vocabulary: `svayam`, `stira_viluva`, `takshana_stiram`, `modati_stiram`, `nishchalam`, `bayati`, `loplane`, `maaragalige`, `maaruthunna`, `vegam`, `daaram_sthaayi`, `maro_peru`, `vaadu`.
- Aggregate and object vocabulary: `vargam`, `nirmaanam`, `kalayika`, `jaabita`, `andariki`, `sontham`, `rakshita`, `mitrudu`, `idi`, `maaya`, `peru_pradesham`, `namoona`, `rakam_peru`, `bhaavana`, `kaavaali`, `rakam_cheppu`, `spashtam`.
- Memory and cast vocabulary: `kotta`, `tolaginchu`, `parimaanam`, `saadharana_maarpu`, `live_maarpu`, `stira_maarpu`, `poorthi_maarpu`, `sari_cheyi`, `sari_kolata`.
- Exception and coroutine vocabulary: `prayatninchu`, `pattuko`, `visuru`, `tappu_ledu`, `vechi_undu`, `madhyalo_ivvu`, `chivarlo_ivvu`.
- Module and other vocabulary: `bhaagam_unit`, `techuko`, `yantra_bhasha`, `mundu_tanikhi`, `rakam_gurtu`, `vellu`.
- Alternative operator words: `mariyu`, `leda`, `kaadu`, `samaana_kaadu`, `bit_mariyu`, `bit_leda`, `veru_leda`, `vyatirekam`, `bit_mariyu_sama`, `bit_leda_sama`, `veru_leda_sama`.

`kriya` has one Version 1 meaning: function declaration. The earlier C++ vocabulary association of `kriya` with operator is not an active operator-overloading feature. Operator overloading is not supported in Version 1.

## 7. Declarations and locations

### 7.1 Variable declaration

```babu
ankhe count;
ankhe age = 21;
padam city = "Hyderabad";
nijama ready = nijam;
```

The form is:

```ebnf
variable-declaration = [ "stiram" ] , type , identifier ,
                       [ "=" , expression ] , ";" ;
```

Rules:
- Type declaration is mandatory.
- Initial value is optional for mutable locations.
- A location without an initializer is uninitialized. Reading it before assignment raises BL6004.
- `stiram` requires an initializer.
- A location's type never changes.
- Assignment must use a value of exactly the declared type. No implicit numeric conversion is performed.
- A declaration is visible from the point immediately after its declaration to the end of its lexical block.
- A nested block may declare a new location with the same name only if shadowing is explicitly permitted by implementation policy. Version 1 disallows shadowing to keep name lookup unambiguous; same-scope and nested-scope collisions both produce BL3001.

### 7.2 Assignment

```babu
count = 10;
count += 2;
```

Compound assignment operators are defined only for compatible operands. `stiram` locations cannot be assigned after initialization.

## 8. Operators

### 8.1 Operators and precedence

Highest to lowest:

| Precedence | Operators | Associativity |
|---:|---|---|
| 1 | `()` function call, `[]` indexing, `.` member access | Left |
| 2 | unary `!`, unary `-`, unary `+` | Right |
| 3 | `*`, `/`, `%` | Left |
| 4 | `+`, `-` | Left |
| 5 | `<`, `<=`, `>`, `>=` | Left |
| 6 | `==`, `!=` | Left |
| 7 | `&&` | Left |
| 8 | `||` | Left |
| 9 | `=`, `+=`, `-=`, `*=`, `/=`, `%=` | Right |

Assignment is a statement-level operation; it does not produce a value.

### 8.2 Operand rules

- Arithmetic `+ - * / %` requires two operands of the same numeric type.
- `+` also concatenates two `padam` values.
- Relational operators require two operands of the same numeric type or two `padam` values. String ordering is lexicographic by Unicode scalar value.
- Equality is defined for equal primitive types and arrays (array equality is identity equality in Version 1).
- `&&`, `||`, and `!` require `nijama`.
- `&&` and `||` use short-circuit evaluation.
- Mixed numeric operations are errors. Convert explicitly with standard-library conversion functions when supported.
- There is no implicit conversion from `nijama` to a number or from a number to `nijama`.

## 9. Expressions and evaluation order

- Operands are evaluated left to right.
- Function arguments are evaluated left to right.
- Array literal elements are evaluated left to right.
- `&&` and `||` short-circuit.
- Assignment evaluates the right-hand expression before storing the result.
- A function call evaluates its callee and then arguments from left to right.
- An expression that causes a runtime error stops the current program and reports the relevant diagnostic.
- Version 1 has no user-defined operator overloading.

## 10. Control flow

### 10.1 Conditional

```babu
aite (age >= 18) {
    chupi("Adult");
} kakapothe {
    chupi("Minor");
}
```

The condition must be `nijama`. There is no truthiness conversion.

### 10.2 While loop

```babu
unnanta_varaku (count < 5) {
    chupi(count);
    count += 1;
}
```

The condition is evaluated before each iteration and must be `nijama`.

### 10.3 Do-while loop

```babu
cheyi {
    count += 1;
} unnanta_varaku (count < 5);
```

The body executes at least once. The trailing semicolon is required.

### 10.4 For loop

```babu
prati (ankhe i = 0; i < 10; i += 1) {
    chupi(i);
}
```

The three clauses are initializer, condition, and update. The initializer may be a declaration or assignment; condition may be omitted and then means true; update may be omitted. Semicolons separating the three clauses are mandatory.

### 10.5 Switch

```babu
ennuko (choice) {
    sandarbham 1:
        chupi("One");
        aapu;
    sandarbham 2:
        chupi("Two");
        aapu;
    saadharanam:
        chupi("Other");
}
```

- The switch expression must be `ankhe`, `akshar`, or `padam`.
- Case labels must be compile-time literals of the same type as the switch expression.
- Duplicate case labels are errors.
- At most one `saadharanam` is permitted.
- Execution begins at the matching arm and falls through unless `aapu` is reached.
- `aapu` exits the nearest loop or switch.
- `konasaagu` skips to the next iteration of the nearest loop and cannot target a switch.

## 11. Functions

### 11.1 Declaration and call

```babu
kriya add(ankhe left, ankhe right) -> ankhe {
    ivvu left + right;
}

ankhe result = add(4, 5);
chupi(result);
```

Grammar:

```ebnf
function-declaration = "kriya" , identifier , "(" ,
                       [ parameter-list ] , ")" , "->" , type ,
                       block ;
parameter-list       = parameter , { "," , parameter } ;
parameter            = type , identifier ;
```

Rules:
- Function parameter types and return type are mandatory.
- Parameters are immutable? No: parameters are mutable local locations in Version 1, unless declared otherwise by a later feature.
- Arguments are passed by value; array values retain the reference semantics specified in Section 5.5.
- Function calls require an exact argument count and exact argument types.
- `ivvu expression;` returns a value matching the declared return type.
- `ivvu;` is permitted only in a `khaali` function.
- A non-`khaali` function must return a value on every reachable path.
- Function overloading is not supported in Version 1.
- Recursion is supported, subject to the runtime call-depth limit.

## 12. Scope and lifetime

- Each function body and each brace-delimited block introduces a lexical scope.
- A location is visible from its declaration to the end of its containing scope.
- Names are case-sensitive.
- Shadowing is disallowed in Version 1.
- Local scalar values live for the duration of their scope.
- Arrays and strings use managed runtime storage. The implementation is responsible for reclaiming unreachable storage.
- There are no raw pointers, manual `new`/`delete`, references, or user-managed destructors in Version 1.

## 13. Standard output and input

The `chupi` built-in writes each argument to standard output, separated by one ASCII space, followed by one newline. Zero arguments writes a blank line. Supported values: `nijama`, `ankhe`, `baagam`, `pedda_baagam`, `akshar`, `padam`. Boolean output is exactly `nijam` or `abaddham`.

Input and conversion functions are specified in `STANDARD_LIBRARY.md`.

## 14. Modules and reserved future features

Version 1 does not support module imports/exports, classes, structs, unions, enums, templates, exceptions, coroutines, inline assembly, raw memory access, or operator overloading. Their words remain reserved. A conforming Version 1 implementation must reject unsupported syntax with BL2020 rather than treating it as an identifier or guessing intended behaviour.

## 15. Grammar (Version 1)

The following EBNF is normative. Lexer tokens are assumed to have already been identified.

```ebnf
program              = { top-level-item } ;
top-level-item       = function-declaration | statement ;

statement            = block
                     | variable-declaration
                     | assignment-statement
                     | expression-statement
                     | if-statement
                     | while-statement
                     | do-while-statement
                     | for-statement
                     | switch-statement
                     | return-statement
                     | break-statement
                     | continue-statement ;

block                = "{" , { statement } , "}" ;

variable-declaration = [ "stiram" ] , type , identifier ,
                       [ "=" , expression ] , ";" ;

assignment-statement = assignable , assignment-operator , expression , ";" ;
assignment-operator  = "=" | "+=" | "-=" | "*=" | "/=" | "%=" ;
assignable           = identifier | identifier , "[" , expression , "]" ;

expression-statement = expression , ";" ;
if-statement         = "aite" , "(" , expression , ")" , block ,
                       [ "kakapothe" , block ] ;
while-statement      = "unnanta_varaku" , "(" , expression , ")" , block ;
do-while-statement   = "cheyi" , block , "unnanta_varaku" ,
                       "(" , expression , ")" , ";" ;
for-statement        = "prati" , "(" , for-initializer , ";" ,
                       [ expression ] , ";" , [ assignment-expression ] ,
                       ")" , block ;
for-initializer     = variable-declaration-no-final-semicolon
                     | assignment-expression ;
variable-declaration-no-final-semicolon
                     = [ "stiram" ] , type , identifier ,
                       [ "=" , expression ] ;
assignment-expression = assignable , assignment-operator , expression ;

switch-statement     = "ennuko" , "(" , expression , ")" , "{",
                       { switch-arm } , "}" ;
switch-arm           = "sandarbham" , literal , ":" , { statement }
                     | "saadharanam" , ":" , { statement } ;

return-statement     = "ivvu" , [ expression ] , ";" ;
break-statement      = "aapu" , ";" ;
continue-statement   = "konasaagu" , ";" ;

function-declaration = "kriya" , identifier , "(" ,
                       [ parameter-list ] , ")" , "->" , type , block ;
parameter-list       = parameter , { "," , parameter } ;
parameter            = type , identifier ;

type                 = primitive-type | type , "[" , "]" ;
primitive-type       = "nijama" | "ankhe" | "baagam"
                     | "pedda_baagam" | "akshar" | "padam" ;

expression           = logical-or ;
logical-or           = logical-and , { "||" , logical-and } ;
logical-and          = equality , { "&&" , equality } ;
equality             = comparison , { ( "==" | "!=" ) , comparison } ;
comparison           = additive , { ( "<" | "<=" | ">" | ">=" ) , additive } ;
additive             = multiplicative , { ( "+" | "-" ) , multiplicative } ;
multiplicative       = unary , { ( "*" | "/" | "%" ) , unary } ;
unary                = ( "!" | "-" | "+" ) , unary | postfix ;
postfix              = primary , { call-suffix | index-suffix | member-suffix } ;
call-suffix          = "(" , [ argument-list ] , ")" ;
index-suffix         = "[" , expression , "]" ;
member-suffix        = "." , identifier ;
argument-list        = expression , { "," , expression } ;

primary              = literal | identifier | array-literal
                     | "(" , expression , ")" ;
array-literal        = "[" , [ expression , { "," , expression } ] , "]" ;
literal              = integer-literal | float-literal | boolean-literal
                     | string-literal | char-literal ;
```

Parser implementation note: the grammar uses `expression` in a few contexts where semantic validation narrows the accepted form. For example, assignment targets must be assignable locations, and switch labels must be literals.

## 16. CLI contract

The executable name is `babu`. Required commands:
- `babu run <file.babu>`: validate and execute.
- `babu check <file.babu>`: validate without executing program behavior.
- `babu --version`: print version.
- `babu --help`: print usage.

Exit codes:
| Code | Meaning |
|---:|---|
| 0 | Success |
| 1 | Runtime error |
| 2 | Source lexical, syntax, or semantic error |
| 64 | Invalid CLI usage |
| 70 | Unexpected internal implementation failure |
| 74 | Input/output file error |

All explanatory CLI text must be Telugu. Command names, options, paths, and version identifiers remain unchanged. `--help` and `--version` output must be stable and tested.

`babu check` uses validation-only evaluation. It validates syntax, declarations, types, calls, control-flow branches, and native argument values, but it does not execute program output, read interactive input, open an SDL window, poll SDL events, or process game input. It is not a dedicated separate semantic-analysis pass: it reuses the interpreter evaluator with validation-only behavior and sample values. A conforming implementation may use a dedicated semantic pass instead, but `babu check` must not execute program side effects.

## 17. Source locations and diagnostics

All diagnostics are governed by `DIAGNOSTICS.md`. Lines and columns are 1-based. Columns count Unicode scalar values; tabs advance to the next 4-column boundary. End positions are exclusive. The compiler must preserve source spans through tokens, AST nodes, and semantic checks.

## 18. Versioning and compatibility

- Language version is independent of interpreter build version.
- A source-level version declaration is not part of Version 1 syntax.
- New keywords may only be introduced in a new language version.
- Existing diagnostic codes and meanings are stable.
- A breaking syntax or semantic change requires a language major-version change.
- Implementations must not silently reinterpret a valid Version 1 program under different semantics.
