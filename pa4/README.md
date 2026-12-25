# PA4 · Scoped Interpreter 🧮

A **C++17** interpreter for a small calculator language, using an ANTLR4 Visitor and a scoped symbol table. This PA is optional.

## ✨ Features

- Supports variable assignment, integer arithmetic (`+`, `-`, `*`, `/`, `%`), and parentheses.
- Evaluates `print` statements, writing one result per line.
- Supports nested blocks: reads search outward, while assignments affect only the current scope.
- Stops on undefined variables and reports the symbol name and source line.

## 🚀 Build and run

Use **Ubuntu 22.04** with a C++17 compiler, CMake, Make, and Python 3. The generated parser and ANTLR4 C++ runtime are included. Run these commands from `pa4/`:

```bash
cmake -S . -B build
cmake --build build -j4
```

If you edit the grammar, run `make antlr` before rebuilding. Regeneration requires **JDK 11+** and uses the bundled ANTLR 4.13.1 JAR.

## 🧪 Try it

Run the included scope example and the local tests:

```bash
./build/interpreter test/resources/example1.in
make test
```

The example prints `15`, `20`, and `10` on separate lines: assigning `a` inside the block leaves the outer `a` unchanged.

The executable takes a **source-file path**. For example, save this as `input.calc` and run `./build/interpreter input.calc`:

```text
a = 6;
print a * (2 + 3);  # prints 30
```

Assignments and `print` statements end with `;`; comments start with `#`. Undefined variables produce `Error: Undefined symbol 'name' at line N` and a nonzero exit status.

The test runner checks three `.ans` reference files and writes `.out` files for all `.in` inputs in `test/resources/`.

## 🧭 Key files

- [Calculator.g4](./Calculator.g4) — grammar for assignments, blocks, and expressions.
- [src/InterpreterVisitor.cpp](./src/InterpreterVisitor.cpp) and [include/SymbolTable.h](./include/SymbolTable.h) — evaluation and scope management.
- [src/main.cpp](./src/main.cpp), [run-test.py](./run-test.py), and [test/resources/](./test/resources/) — command-line entry point and local tests.
