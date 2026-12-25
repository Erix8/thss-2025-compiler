# 📑 Assembly and Compilation Principles - My PA Solutions

This repository contains my personal solutions to the course assignments (PA). The original framework code is from [Nboxff/thss-2025-compiler](https://github.com/Nboxff/thss-2025-compiler).

## 🗺️ Programming Assignments

| PA# | Content |
| --- | ------- |
| [PA1](./pa1/README.md) | Write a SysY lexical analyzer (g4 file) using ANTLR4, recognizing keywords, identifiers, integer constants, operators, and comments |
| [PA2](./pa2/README.md) | Handwrite a C++ lexical analyzer (DragonLexer), implementing longest-match and rule priority |
| [PA3](./pa3/README.md) | ANTLR4-based syntax analysis, implementing a SysY code formatting tool (SysYFormatter, Visitor pattern) |
| [PA4](./pa4/README.md) | Program interpreter (symbol table & semantic analysis), supporting variables, integer arithmetic, print, and error checking (**optional**) |
| [PA5](./pa5/README.md) | Assembly exercises I: add/subtract/multiply, variable byte sizes, array byte size (masm32) |
| [PA6](./pa6/README.md) | Assembly exercises II: procedure parameters / string concatenation / low-8-bit bubble sort (**optional**) |

## 🏹 Development Environment

The compiler parts of assignments (PA1-PA4) were designed to run on Ubuntu 22.04, the following dependencies are recommended:

``` bash
sudo apt-get update && sudo apt-get upgrade
sudo apt-get install build-essential cmake git pkg-config python3 openjdk-11-jdk curl clangd
```

For assembly parts (PA5-PA6), an **Windows environment and masm32 is required**, Irvine and Visual Studio are recommended for programming.

## 📚 Academic integrity

### 清华大学学生纪律处分管理规定实施细则

#### 第六章　学术不端、违反学习纪律的行为与处分

第二十一条 有下列违反课程学习纪律情形之一的，给予警告以上、留校察看以下处分：

（一）课程作业抄袭严重的；

（二）实验报告抄袭严重或者篡改实验数据的；

（三）期中、期末课程论文抄袭严重的；

（四）在课程学习过程中严重弄虚作假的其他情形。
