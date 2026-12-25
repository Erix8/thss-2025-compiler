# PA2 · Handwritten Lexer 🔎

A **C++17** lexer that implements token recognition by hand, with longest-match scanning and keyword priority.

## ✨ Features

- Recognizes `if` / `else`, letter-led alphanumeric identifiers, operators, and punctuation.
- Supports integers, real numbers, scientific notation, and apostrophe digit separators such as `1'000`.
- Recognizes relational operators including `=`, `<>`, `<=`, and `>=`.
- Tracks line numbers, skips whitespace, and reports unrecognized characters as `UNKNOWN` tokens.

## 🚀 Build and run

Requires a **C++17 compiler and CMake**. ANTLR is not needed to build this lexer. Run these commands from `pa2/`:

```bash
cmake -S . -B build
cmake --build build -j4
```

The executable reads source text from **standard input** and writes one token per line to standard output.

## 🧪 Try it

```bash
printf 'if x <= 10' | ./build/dragon_lexer
```

Expected output:

```text
IF if at Line 1.
IDENT x at Line 1.
LE <= at Line 1.
INT 10 at Line 1.
```

To scan a file, use `./build/dragon_lexer < input.txt`. Whitespace and the end-of-file token are omitted from the output.

## 🧭 Key files

- [src/DragonLexer.cpp](./src/DragonLexer.cpp) — token scanning and longest-match logic.
- [src/Lexer.cpp](./src/Lexer.cpp), [src/KeywordTable.cpp](./src/KeywordTable.cpp), and [src/Token.cpp](./src/Token.cpp) — character input, keywords, and token names.
- [DragonLexerGrammar.g4](./DragonLexerGrammar.g4) — reference lexical rules; not used during the C++ build.
