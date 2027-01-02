# BABU-LANG Version 1 coding instructions

## Authority

- Root `LANGUAGE_SPEC.md` is normative for Version 1 grammar and semantics.
- Root `STANDARD_LIBRARY.md` is normative for Version 1 built-ins.
- Root `DIAGNOSTICS.md` is normative for exact diagnostic codes and Telugu messages.
- `docs/KEYWORD_REGISTRY.md` is vocabulary inventory only. It never overrides the root documents.
- `docs/language-specification.md` is historical reference only.
- `docs/mvp-syntax.md` describes the old interpreter MVP and must not be used for generated V1 programs.

## Generated BABU-LANG programs

Generate Version 1 `.babu` programs with explicit typed declarations and V1 keywords. Never generate `astiram`, `fun`, `return`, `pampu` return, old `integer`/`float`/`string` types, or inferred declarations.

Active V1 types: `nijama`, `ankhe`, `baagam`, `pedda_baagam`, `akshar`, `padam`, `khaali`.
Active V1 literals/keywords: `nijam`, `abaddham`, `sunyam`, `stiram`, `aite`, `kakapothe`, `unnanta_varaku`, `cheyi`, `prati`, `aapu`, `konasaagu`, `ennuko`, `sandarbham`, `saadharanam`, `kriya`, `ivvu`, `chupi`, `pampu`.

`pampu` is reserved export, not return. Use `ivvu` for returns.

Example:

```babu
kriya add(ankhe left, ankhe right) -> ankhe {
    ivvu left + right;
}

ankhe result = add(7, 5);
chupi(result);
```

Use explicit types:

```babu
stiram padam greeting = "Namaste";
ankhe count = 3;
nijama ready = nijam;
akshar letter = 'A';
pedda_baagam ratio = 1.25;
ankhe[] values = [1, 2, 3];
```

Use V1 conditions, loops, switch, arrays, and standard-library built-ins exactly as defined by the root documents:

- `aite(...) { ... } kakapothe { ... }`
- `unnanta_varaku(...) { ... }`
- `cheyi { ... } unnanta_varaku(...);`
- `prati(init; condition; update) { ... }`
- `ennuko(value) { sandarbham literal: ... saadharanam: ... }`
- `read_line`, `to_ankhe`, `to_baagam`, `to_pedda_baagam`, `to_padam`, `length`, `substring`, `contains`

Native SDL3 graphics host API (implementation extension, not normative STANDARD_LIBRARY):

- `game_open(ankhe width, ankhe height, padam title) -> nijama`
- `game_next_frame() -> nijama`
- `key_down(padam key) -> nijama`
- `clear(padam colour) -> khaali`
- `draw_rect(ankhe x, ankhe y, ankhe width, ankhe height, padam colour) -> khaali`
- `draw_text(ankhe x, ankhe y, padam value, ankhe size, padam colour) -> khaali`
- `present() -> khaali`

Keyboard identifiers: `W`, `A`, `S`, `D`, `UP`, `DOWN`, `LEFT`, `RIGHT`, `ESCAPE`.

Do not claim that the current C++ interpreter fully implements normative V1. Implementation changes must be validated against the root authority and exact Telugu diagnostics.
