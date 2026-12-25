# My Assembly and Compilation Coursework 🛠️

Welcome! This repository collects my solutions to the **Assembly and Compilation Principles** programming assignments: SysY lexers, a code formatter, a small interpreter, and x86 assembly exercises. From source text to tokens, syntax trees, and stack frames. ✨

## 🗺️ Assignment map

| PA# | Focus | Implementation |
| --- | ----- | -------------- |
| [PA1](./pa1/README.md) | ANTLR4 lexer: keywords, identifiers, integer constants, operators, and comments | [SysY grammar](./pa1/SysYLexer.g4) |
| [PA2](./pa2/README.md) | Handwritten C++ lexer: longest match and rule priority | [DragonLexer](./pa2/src/DragonLexer.cpp) |
| [PA3](./pa3/README.md) | SysY parsing and code formatting with the Visitor pattern | [SysYFormatter](./pa3/src/SysYFormatter.cpp) |
| [PA4](./pa4/README.md) | Interpreter: scoped variables, integer arithmetic, printing, and error handling | [InterpreterVisitor](./pa4/src/InterpreterVisitor.cpp) |
| [PA5](./pa5/README.md) | Assembly basics: addition, multiplication, and variable / array sizes | [Tasks 1–3](./pa5/) |
| [PA6](./pa6/README.md) | Assembly procedures: stack parameters, string concatenation, and low-byte bubble sort | [Task 2](./pa6/2.asm) only |

PA4 and PA6 are optional assignments. **PA6 currently includes only Task 2**; Tasks 1 and 3 are not implemented. Each PA's README contains the full requirements and local instructions. 📚

## 🚀 Getting started

Choose a PA and work from its directory. The assignments use two development environments:

- **PA1–PA4 · Compiler tools:** Ubuntu 22.04 is the course's recommended environment. PA1 uses Java and ANTLR4; PA2–PA4 use C++17 and CMake, with Python 3 for helper scripts. The ANTLR 4.13.1 JAR is included in PA1, PA3, and PA4; PA3 and PA4 also bundle the C++ runtime.
- **PA5–PA6 · Assembly:** Use Windows with MASM32 and a 32-bit build configuration. The solutions use `msvcrt.inc` / `msvcrt.lib` for C runtime output; see each PA's README for the tasks.

For the compiler assignments, install the common dependencies on Ubuntu:

```bash
sudo apt-get update
sudo apt-get install build-essential cmake git pkg-config python3 openjdk-11-jdk curl
```

Try the formatter first! From the repository root:

```bash
cd pa3
cmake -S . -B build
cmake --build build -j4
./build/sysy_formatter test/resources/example.c
make test
```

PA2 and PA4 use the same CMake build commands in their own directories, producing `build/dragon_lexer` and `build/interpreter`. PA4 also provides `make test`. For PA3 and PA4, `make antlr` regenerates the lexer/parser code if you edit the grammar.

## 🙌 Acknowledgments

- **Course materials and framework:** Thanks to the course team and [Nboxff/thss-2025-compiler](https://github.com/Nboxff/thss-2025-compiler) for the assignment materials and original framework. See the repository's [MIT license](./LICENSE).
- **ANTLR4:** Thanks to the contributors behind the lexer/parser generator and the bundled C++ runtime used in these assignments.

## 📚 Academic integrity

### 清华大学学生纪律处分管理规定实施细则

#### 第六章　学术不端、违反学习纪律的行为与处分

第二十一条 有下列违反课程学习纪律情形之一的，给予警告以上、留校察看以下处分：

（一）课程作业抄袭严重的；

（二）实验报告抄袭严重或者篡改实验数据的；

（三）期中、期末课程论文抄袭严重的；

（四）在课程学习过程中严重弄虚作假的其他情形。
