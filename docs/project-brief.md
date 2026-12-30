# BABU Project Brief

This brief is retained as a short project overview. The canonical context is [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md).

BABU is a Telugu-inspired programming language that uses familiar terminology in Latin-script transliteration. Its goal is to become a complete, independently usable language with a runtime, standard library, CLI, editor tooling and eventually BABU Studio.

The current repository contains an experimental C++17 interpreter MVP, not a complete compiler or standalone distribution.

The agreed variable syntax uses explicit types: `ankhe`, `akshar`, `padam`, and `bagam`. `stiram` is exclusively a constant modifier. `kriya`, `pampu`, and `chupi` are the agreed function, return, and output keywords.

All keywords and identifiers use Latin-script transliteration or ordinary Latin identifiers. Unicode, including Telugu text, is supported in strings and output.

The current parser does not implement these explicit declarations and still accepts inferred declarations including `astiram`. That behavior is not the agreed syntax and must not be retained; existing examples and tests are to be migrated.
