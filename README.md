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

PA4 and PA6 are optional assignments. **PA6 currently includes only Task 2**; Tasks 1 and 3 are not implemented. Each PA's README provides a concise overview, build steps, and usage examples. 📚

## 🚀 Getting started

Choose a PA and work from its directory. The assignments use two development environments:

- **PA1–PA4 · Compiler tools:** Ubuntu 22.04 is the course's recommended environment. PA1 uses Java and ANTLR4; PA2–PA4 use C++17 and CMake, with Python 3 for helper scripts. The ANTLR 4.13.1 JAR is included in PA1, PA3, and PA4; PA3 and PA4 also bundle the C++ runtime.
- **PA5–PA6 · Assembly:** Use Windows and the [MASM32 SDK](https://www.masm32.com/download.htm) for 32-bit x86 programs. See the [setup below](#windows-assembly-setup); each PA includes command-line build examples.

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

### Windows assembly setup

Install the MASM32 SDK on Windows; the examples assume `C:\masm32`. On macOS or Linux, use a Windows machine or a compatible Windows VM. Installers, course resource packs, VM images, and Visual Studio project files are not bundled in this repository.

The [PA5](./pa5/README.md) and [PA6](./pa6/README.md) READMEs show builds with the SDK's `ml.exe` and `link.exe`. For **Visual Studio** debugging:

1. Install the **Desktop development with C++** workload, create an empty C++ project, and select **Debug + Win32/x86**.
2. Enable **Build Dependencies > Build Customizations > masm**, then add one task's `.asm` file. Each task has its own entry point, so build it in a separate project.
3. Set **Microsoft Macro Assembler > General > Include Paths** to `C:\masm32\include`, and **Linker > General > Additional Library Directories** to `C:\masm32\lib`.
4. Set **Linker > System > SubSystem** to **Console**. Apply settings to the configuration and platform you are building.

The sources use `msvcrt.inc` / `msvcrt.lib` for C runtime output and do not require Irvine32. Run the executable from a terminal or set a breakpoint to view its output. If MASM reports invalid characters, check the source encoding; older toolchains may need a GB2312-encoded working copy for Chinese comments.

Command-line options: [Microsoft MASM reference](https://learn.microsoft.com/en-us/cpp/assembler/masm/ml-and-ml64-command-line-reference).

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
