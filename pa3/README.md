# PA3 · SysY Formatter 🎨

A **C++17** code formatter that parses SysY with ANTLR4 and uses a Visitor to generate consistently formatted source code.

## ✨ Features

- Handles declarations, arrays, functions, expressions, and control-flow statements.
- Applies two-space indentation and consistent spacing around operators and after commas.
- Places statements on separate lines and normalizes brace layout.
- Removes comments from the formatted output.

## 🚀 Build and run

Use **Ubuntu 22.04** with a C++17 compiler, CMake, Make, and Python 3. The generated parser and ANTLR4 C++ runtime are included. Run these commands from `pa3/`:

```bash
cmake -S . -B build
cmake --build build -j4
```

If you edit the grammar, run `make antlr` before rebuilding. Regeneration requires **JDK 11+** and uses the bundled ANTLR 4.13.1 JAR.

## 🧪 Try it

Format the included sample and run the local tests:

```bash
./build/sysy_formatter test/resources/example.c
make test
```

The executable takes a **source-file path** and writes formatted code to standard output. To save the result, use `./build/sysy_formatter input.sy > formatted.sy`.

The test runner compares five sample outputs with their `.ans` files and writes generated `.out` files to `test/resources/`.

## 🧭 Key files

- [SysYLexer.g4](./SysYLexer.g4) and [SysYParser.g4](./SysYParser.g4) — SysY lexical and syntax rules.
- [src/SysYFormatter.cpp](./src/SysYFormatter.cpp) and [include/SysYFormatter.h](./include/SysYFormatter.h) — Visitor-based formatting logic.
- [src/main.cpp](./src/main.cpp), [run-test.py](./run-test.py), and [test/resources/](./test/resources/) — command-line entry point and local tests.
