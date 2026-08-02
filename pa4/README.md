# PA4: Program Interpreter (Symbol Table & Semantic Analysis)

This assignment is optional and carries a small amount of extra credit.

Before Starting

**Obtain the PA4 framework code with the following commands** (assuming you have already set up your repository as required in PA2):

```
git fetch upstream
git checkout main       # switch to your local branch
git merge upstream/main # merge the upstream changes
```

You can also manually download the `pa4` folder from the course repository and copy it into the root of your local project.

## Assignment Description

Interpreted execution does not require compiling the program in advance; instead, the interpreter reads the source code line by line and executes it while parsing. This approach offers fast startup, good cross-platform compatibility, and ease of debugging, but its runtime efficiency is generally lower than compiled execution. Languages such as Python and JavaScript often use interpreted execution, which suits script development, rapid iteration, or scenarios requiring dynamic adjustment — essentially trading some runtime performance for greater flexibility.

In PA4, you will implement a simple program interpreter that supports the following features:

1. **Variable definition**: Support defining multiple variables, e.g., `a = 1`, and using the variable within its scope.
2. **Integer arithmetic**: Support five basic integer operations: addition (`+`), subtraction (`-`), multiplication (`*`), integer division (`/`), and modulo (`%`).
3. **Print statements**: Support printing the value of a variable or expression using the `print` keyword.
4. **Error checking**: When accessing an undefined variable, return an error immediately and stop executing subsequent statements.

### Part 0: Environment Setup

The environment setup for this assignment is identical to PA3.

### Part 1: Implementing the Program Interpreter

The grammar rules describing the language for this assignment are already provided:

**Calculator.g4**

```
grammar Calculator;

program: statement+ EOF;

statement
    : assignment
    | block
    | printStmt
    ;

assignment: ID '=' expr ';';

block: '{' statement* '}';

printStmt: 'print' expr ';';

expr
    : '(' expr ')'                # parenExpr
    | ID                          # lvalExpr
    | INT                         # intExpr
    | expr (MUL | DIV | MOD) expr # mulExpr
    | expr (PLUS | MINUS) expr    # plusExpr
    ;


INT: [0-9]+;
ID: [a-zA-Z_][a-zA-Z0-9_]*;

MUL: '*';
DIV: '/';
MOD: '%';
PLUS: '+';
MINUS: '-';

WS: [ \t\r\n]+ -> skip;
COMMENT: '#' ~[\r\n]* -> skip;
```

In the PA4 framework code, the g4 file is already implemented and the corresponding lexer and parser code has been generated. You may modify the g4 file and run `make antlr` to regenerate the lexer and parser code.

The program input is a piece of code conforming to the grammar rules above. You need to output the result of each `print` statement, one result per line.

The special features of this small language are described below:

- An inner scope can access variables of outer scopes, but cannot modify variables of outer scopes. If you try to modify an outer-scope variable in an inner scope, a new local variable is created whose lifetime matches that scope.
- Variable shadowing: as in C, when an outer scope defines a variable and an inner scope defines a variable with the same name, the outer variable is temporarily shadowed within the inner scope.
- Sequential execution: statements are executed in the order they appear.

#### Sample Input

```
a = 10;
{
    b = a + 5;
    print b;  # outputs 15
    a = 20;
    print a;  # outputs 20
}
print a;  # outputs 10 (the modification in the inner scope does not affect the outer scope, similar to function scoping in Python)
```

#### Sample Output

```
15
20
10
```

It is guaranteed that all arithmetic stays within the int32 range.

#### Part 1 Guide

When you observe the sample input above, you should realize that the core of PA4 is to design a **symbol table** to manage variable definitions. Specifically, given a symbol name, you need to obtain the value corresponding to that symbol.

The symbol table should have the following two functions:

- **Insert**: when defining a new symbol, add the symbol name and its corresponding information to the symbol table
- **Lookup**: when using a symbol, determine whether the symbol table contains the symbol's information, and retrieve all the information of that symbol from the table

What information should be stored in the symbol table?

This depends on you; as long as it is convenient, you can put any content into the symbol table. In compiler type checking, the symbol table needs to store the type information of variables; in LLVM IR generation, the symbol table should store the corresponding Value (specifically, virtual registers).

When considering the **scope** of symbols, note that: every time a new code block is entered, a new scope is opened; and when exiting that code block, the scope returns to its previous state.

You may create new `.h` and `.cpp` files as needed. Completing Part 1 earns 76% of the total score for PA4.

### Part 2: Error Handling

In Part 2, you need to handle access to undefined variables. When a symbol not present in the symbol table is accessed, you need to return an error and stop execution.

You need to output an error message to stdout in the format: `Error: Undefined symbol 'symbol_name' at line xxx`.

#### Sample Input

```
a = 1;
print a;
a = b + 1;
print a;
```

#### Sample Output

```
1
Error: Undefined symbol 'b' at line 3
```

### Building and Testing

PA4 uses CMake to build the project. You can also compile all the .cpp files yourself. The following uses CMake as an example; run these commands in the project root:

```
mkdir build
cd build
cmake ..
make -j4
```

At this point, an executable named `interpreter` will be generated in the `build/` directory. Run `./interpreter` to run the program interpreter.

Alternatively, you can configure modern programming tools such as CLion / VSCode to build and run via a GUI.

For PA4, 3 local test cases are provided. You can run `make test` in the `pa4` directory to visualize the test results.

Passing the local tests does not guarantee passing the automated grading tests. **When you fail a hidden test case, you need to design your own test cases for debugging.**

### Submission and Grading

Run `python package.py` in the project root (pa4/) to generate the ZIP archive for submission.

The expected structure of the archive is as follows:

```
project.zip
├── CMakeLists.txt                  # CMake file
├── Calculator.g4                   # Grammar rule file
├── include                         # Header files
│   ├── InterpreterVisitor.h        # Your Visitor header file
│   └── ...                         # Other header files you define yourself
└── src     
    ├── InterpreterVisitor.cpp      # Your Visitor implementation file
    ├── ...                         # Other .cpp files you define yourself
    ├── antlr
    │   ├── Calculator.interp
    │   ├── Calculator.tokens
    │   ├── CalculatorBaseVisitor.cpp
    │   ├── CalculatorBaseVisitor.h
    │   ├── CalculatorLexer.cpp
    │   ├── CalculatorLexer.h
    │   ├── CalculatorLexer.interp
    │   ├── CalculatorLexer.tokens
    │   ├── CalculatorParser.cpp
    │   ├── CalculatorParser.h
    │   ├── CalculatorVisitor.cpp
    │   └── CalculatorVisitor.h
    └── main.cpp
```

After submitting, an automated grading system will build and test your project automatically. You may resubmit multiple times, and your highest score will be used as your final grade.

---

After completing PA4, you have basically learned how to design a symbol table and manage scopes. After completing PA3 to become familiar with the Visitor pattern, PA4 should be relatively easy.

---

## Project Notes

This directory contains the completed implementation for PA4:

- `Calculator.g4` — the ANTLR4 grammar for the small interpreted language
- `include/InterpreterVisitor.h` / `src/InterpreterVisitor.cpp` — the Visitor-based interpreter implementation
- `include/SymbolTable.h` — the symbol table implementation for variable management and scoping
- `src/main.cpp` — program entry point that reads the source program from stdin and runs the interpreter
- `src/antlr/` — generated ANTLR4 lexer/parser/visitor code
- `Makefile` — provides `make antlr` (regenerate parser code) and `make test` (run local tests)
- `CMakeLists.txt` — CMake build configuration
- `run-test.py` / `package.py` — test helper and packaging script that produces `project.zip` for submission