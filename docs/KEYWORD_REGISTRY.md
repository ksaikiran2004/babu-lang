# BABU-LANG Keyword Registry --- User Decisions

**Version:** Draft 0.2\
**Status:** The mappings below are recorded exactly as supplied by the
user. They are not yet implemented or declared final language semantics.

## Syntax direction

-   Python-inspired syntax.
-   Compound blocks use `{` and `}`.
-   Indentation is for readability, not block structure.
-   No colon introduces a block.
-   Arithmetic and other operator symbols remain familiar C/C++ symbols.

## User-provided keyword mappings

### 1. Primitive Types & Literals

  C++ keyword / concept   BABU-LANG keyword   Meaning / derivation
  ----------------------- ------------------- -----------------------------------
  `bool`                  `nijama`            True/false check
  `char`                  `akshar`            (Fixed) Letter / character
  `char8_t`               `akshar8`           8-bit character
  `char16_t`              `akshar16`          16-bit character
  `char32_t`              `akshar32`          32-bit character
  `wchar_t`               `pedda_akshar`      Wide character
  `(String)`              `padam`             (Fixed) Word / string
  `int`                   `ankhe`             (Fixed) Number / integer
  `float`                 `baagam`            (Fixed) Fractional / decimal part
  `double`                `pedda_baagam`      Double-precision decimal
  `short`                 `chinna`            Small / short modifier
  `long`                  `pedda`             (Fixed) Big / long modifier
  `signed`                `gurtu`             Signed (+/-)
  `unsigned`              `gurtu_leni`        Unsigned (positive only)
  `void`                  `khaali`            Empty / no-value
  `true`                  `nijam`             True
  `false`                 `abaddham`          False
  `nullptr`               `sunyam`            Zero / null pointer

### 2. Control Flow

  C++ keyword / concept   BABU-LANG keyword   Meaning / derivation
  ----------------------- ------------------- ----------------------
  `if`                    `aite`              (Fixed) If
  `else`                  `kakapothe`         (Fixed) Else
  `switch`                `ennuko`            Choose / select
  `case`                  `sandarbham`        Case / situation
  `default`               `saadharanam`       Default
  `while`                 `unnanta_varaku`    While / as long as
  `do`                    `cheyi`             Do
  `for`                   `prati`             For each / for
  `break`                 `aapu`              Stop / break
  `continue`              `konasaagu`         Continue
  `return`                `ivvu`              Return / give back
  `goto`                  `vellu`             Go to

### 3. Declarations & Qualifiers

  C++ keyword / concept   BABU-LANG keyword   Meaning / derivation
  ----------------------- ------------------- -------------------------
  `const`                 `stiram`            (Fixed) Constant
  `auto`                  `svayam`            Automatic
  `constexpr`             `stira_viluva`      Constant expression
  `consteval`             `takshana_stiram`   Immediate constant
  `constinit`             `modati_stiram`     Constant initialization
  `static`                `nishchalam`        Static / unmoving
  `extern`                `bayati`            External
  `inline`                `loplane`           Inline
  `mutable`               `maaragalige`       Mutable
  `volatile`              `maaruthunna`       Volatile
  `register`              `vegam`             Fast / register
  `thread_local`          `daaram_sthaayi`    Thread-local
  `typedef`               `maro_peru`         Type alias
  `using`                 `vaadu`             Using

### 4. Classes, Types & Templates

  C++ keyword / concept   BABU-LANG keyword   Meaning / derivation
  ----------------------- ------------------- ----------------------
  `class`                 `vargam`            Class
  `struct`                `nirmaanam`         Structure
  `union`                 `kalayika`          Union
  `enum`                  `jaabita`           Enumeration / list
  `public`                `andariki`          Public
  `private`               `sontham`           Private
  `protected`             `rakshita`          Protected
  `friend`                `mitrudu`           Friend
  `this`                  `idi`               This
  `virtual`               `maaya`             Virtual
  `operator`              `kriya`             Operator
  `namespace`             `peru_pradesham`    Namespace
  `template`              `namoona`           Template
  `typename`              `rakam_peru`        Typename
  `concept`               `bhaavana`          Concept
  `requires`              `kaavaali`          Requires
  `decltype`              `rakam_cheppu`      Query declared type
  `explicit`              `spashtam`          Explicit

### 5. Memory, Casts & Exceptions

  C++ keyword / concept   BABU-LANG keyword     Meaning / derivation
  ----------------------- --------------------- ----------------------
  `new`                   `kotta`               New allocation
  `delete`                `tolaginchu`          Delete / remove
  `sizeof`                `parimaanam`          Size of
  `static_cast`           `saadharana_maarpu`   Static cast
  `dynamic_cast`          `live_maarpu`         Dynamic cast
  `const_cast`            `stira_maarpu`        Const cast
  `reinterpret_cast`      `poorthi_maarpu`      Reinterpret cast
  `alignas`               `sari_cheyi`          Align as
  `alignof`               `sari_kolata`         Alignment query
  `try`                   `prayatninchu`        Try
  `catch`                 `pattuko`             Catch
  `throw`                 `visuru`              Throw
  `noexcept`              `tappu_ledu`          No exception

### 6. Coroutines, Modules & Misc

  C++ keyword / concept   BABU-LANG keyword   Meaning / derivation
  ----------------------- ------------------- ------------------------
  `co_await`              `vechi_undu`        Await
  `co_yield`              `madhyalo_ivvu`     Yield
  `co_return`             `chivarlo_ivvu`     Coroutine return
  `module`                `bhaagam_unit`      Module
  `import`                `techuko`           Import
  `export`                `pampu`             Export
  `asm`                   `yantra_bhasha`     Inline assembly
  `static_assert`         `mundu_tanikhi`     Compile-time assertion
  `typeid`                `rakam_gurtu`       Runtime type ID

### 7. Alternative Operator Tokens

  C++ keyword / concept   BABU-LANG keyword   Meaning / derivation
  ----------------------- ------------------- ----------------------
  `and`                   `mariyu`            Logical AND
  `or`                    `leda`              Logical OR
  `not`                   `kaadu`             Logical NOT
  `not_eq`                `samaana_kaadu`     Not equal
  `bitand`                `bit_mariyu`        Bitwise AND
  `bitor`                 `bit_leda`          Bitwise OR
  `xor`                   `veru_leda`         Bitwise XOR
  `compl`                 `vyatirekam`        Bitwise NOT
  `and_eq`                `bit_mariyu_sama`   Bitwise AND assign
  `or_eq`                 `bit_leda_sama`     Bitwise OR assign
  `xor_eq`                `veru_leda_sama`    Bitwise XOR assign

## Decisions to revisit (without silently changing the supplied choices)

1.  `return` → `ivvu`, while `export` → `pampu`. The earlier provisional
    use of `pampu` for return should be retired.
2.  `operator` → `kriya`. Earlier project notes used `kriya` for
    function declarations, so function syntax needs a separate decision.
3.  `bool` → `nijama`, while `true` → `nijam`. Confirm whether this
    distinction is intentional.
4.  `float` → `baagam` is the latest supplied spelling. Earlier notes
    used `bagam`; this file preserves `baagam`.
5.  `(String)` → `padam` is a BABU type concept, not a C++ reserved
    keyword.
6.  C++ unsigned integers include zero; the supplied gloss says
    "positive only". BABU's exact semantics need a later decision.
7.  `for` → `prati` is glossed "for each / for". Decide later whether
    BABU supports range-based iteration, C-style loops, or both.
8.  `short` and `long` are modifiers; combinations such as `long long`
    need a grammar decision.

## Change-control

-   Preserve the supplied spellings exactly unless the user explicitly
    changes them.
-   Do not invent translations for unlisted words.
-   Do not mark a keyword implemented until lexer/parser support and
    tests exist.
-   Update this registry, specification, tests, examples, syntax
    highlighting and AI instructions together when an approved keyword
    changes.
