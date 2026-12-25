# PA1 · ANTLR4 Lexer 🔎

A lexer for **SysY**, a simplified C language, generated from an ANTLR4 grammar.

## ✨ Features

- Recognizes SysY keywords, identifiers, operators, and punctuation.
- Supports decimal, octal, and hexadecimal integer constants.
- Skips whitespace and single-line / block comments.

## 🚀 Build and run

Requires **JDK 11+**. The ANTLR 4.13.1 JAR is included; no separate ANTLR installation is needed. Run these commands from `pa1/`:

```bash
java -jar antlr-4.13.1-complete.jar SysYLexer.g4
javac -cp "antlr-4.13.1-complete.jar:." SysYLexer.java
```

Rerun both commands after changing the grammar. On Windows, replace `:` with `;` in the classpath.

## 🧪 Try it

Print the token stream for the included sample:

```bash
java -cp "antlr-4.13.1-complete.jar:." org.antlr.v4.gui.TestRig SysYLexer tokens -tokens test/test.sy
```

Each token includes its text, type, source position, and line / column. Replace `test/test.sy` with your own source file, or omit the path to read from standard input.

## 🧭 Key files

- [SysYLexer.g4](./SysYLexer.g4) — lexical rules and integer formats.
- [test/test.sy](./test/test.sy) — sample input covering tokens and comments.
- `antlr-4.13.1-complete.jar` — bundled generator and Java runtime.
