# PA3: Code Formatting (ANTLR4-Based Syntax Analysis)

## Prerequisites

✅ Complete PA1: Lexical Analyzer Based on ANTLR4

Before Starting

**Obtain the PA3 framework code with the following commands** (assuming you have already set up your repository as required in PA2):

```
git fetch upstream
git checkout main       # switch to your local branch
git merge upstream/main # merge the upstream changes
```

You can also manually download the `pa3` folder from the course repository and copy it into the root of your local project.

## Assignment Description

Code formatting is the process of re-typesetting source code according to a unified style standard. Its purpose is to improve the readability, consistency, and maintainability of the code without changing its actual functionality or behavior. Modern IDEs (such as CLion and VSCode) all have code formatting capabilities, and most open-source projects usually require submitted code to be formatted before merging a pull request.

In PA1, you used ANTLR4 to build a lexical analyzer capable of recognizing the basic tokens of the SysY language (a simplified C language). In this assignment, you will build on ANTLR4's parsing capabilities to construct a code formatting tool that automatically formats syntactically valid SysY code according to a specified code style.

### Part 0: Environment Setup

In this assignment, you need to complete the experiment on Ubuntu 22.04.

- For Windows users, WSL2 or Docker is recommended as the development environment; you may also install a virtual machine.
- For macOS users, Docker or a virtual machine is recommended as the development environment.
- For users of other Linux distributions, you need to pay attention to the differences from Ubuntu 22.04.

This assignment is written in C++17 and uses CMake as the build tool. Install the necessary dependencies with the following commands:

```
sudo apt update
sudo apt install build-essential cmake git pkg-config python3 openjdk-11-jdk curl
```

ANTRL4-Cpp runtime is additionally required for C++; it has already been provided in the framework code, so no further action is needed.

### Part 1: Writing the SysYParser.g4 File

Before starting the code formatting task, you need to complete the `SysYParser.g4` file to perform syntax analysis of the SysY language. Place both `SysYLexer.g4` and `SysYParser.g4` in the `pa3/` project root directory. Completing the g4 files earns 25% of the total score for PA3.

#### SysY Grammar Rules

In this assignment, the extended Backus-Naur Form (EBNF) is used to represent the grammar rules of the SysY language, where:

- The symbol `[...]` indicates that the content inside the square brackets is optional
- The symbol `{...}` indicates that the content inside the curly braces can be repeated zero or more times
- Terminals are either strings enclosed in single quotes or tokens such as `Ident` and `IntConst`

The SysY grammar rules are as follows:

```
CompUnit       ->     [CompUnit] (Decl | FuncDef)
Decl           ->     ConstDecl | VarDecl
ConstDecl      ->     'const' BType ConstDef { ',' ConstDef } ';'
BType          ->     'int'
ConstDef       ->     Ident { '[' ConstExp ']' } '=' ConstInitVal
ConstInitVal   ->     ConstExp 
                      | '{' [ ConstInitVal { ',' ConstInitVal } ] '}'
VarDecl        ->     BType VarDef { ',' VarDef } ';'
VarDef         ->     Ident { '[' ConstExp ']' } 
                      | Ident { '[' ConstExp ']' } '=' InitVal
InitVal        ->     Exp | '{' [ InitVal { ',' InitVal } ] '}'
FuncDef        ->     FuncType Ident '(' [ FuncFParams ] ')' Block
FuncType       ->     'void' | 'int'
FuncFParams    ->     FuncFParam { ',' FuncFParam }
FuncFParam     ->     BType Ident [ '[' ']' { '[' Exp ']' } ]
Block          ->     '{' { BlockItem } '}'
BlockItem      ->     Decl | Stmt
Stmt           ->     LVal '=' Exp ';' | [ Exp ] ';' | Block 
                      | 'if' '(' Cond ')' Stmt [ 'else' Stmt ] 
                      | 'while' '(' Cond ')' Stmt 
                      | 'break' ';' | 'continue' ';' 
                      | 'return' [ Exp ] ';'
Exp            ->     AddExp
Cond           ->     LOrExp
Lval           ->     Ident {'[' Exp ']'}
PrimaryExp     ->     '('Exp')'|LVal|Number
Number         ->     IntConst
UnaryExp       ->     PrimaryExp | Ident '('[FuncRParams]')' | UnaryOp UnaryExp
UnaryOp        ->     '+' | '−' | '!'
FuncRParams    ->     Exp { ',' Exp }
MulExp         ->     UnaryExp | MulExp ('*' | '/' | '%') UnaryExp
AddExp         ->     MulExp | AddExp ('+' | '−') MulExp
RelExp         ->     AddExp | RelExp ('<' | '>' | '<=' | '>=') AddExp
EqExp          ->     RelExp | EqExp ('==' | '!=') RelExp
LAndExp        ->     EqExp | LAndExp '&&' EqExp
LOrExp         ->     LAndExp | LOrExp '||' LAndExp
ConstExp       ->     AddExp 
```

Note that `CompUnit` is used as the entry rule by the test program. Therefore, in the `SysYParser.g4` file, you must include a grammar rule named `compUnit`.

#### Part 1 Guide

As long as the grammar rules above are satisfied, you are free to edit the ANTLR4 files, including (but not limited to) adding grammar rule nodes and comments.

Note: Comments in g4 files can actually affect code generation; you may review the ANTLR4 documentation on this topic.

In PA3, you first need to copy the lexical rule file you implemented in PA1 and reference it from `SysYParser.g4`, similar to using an `include` statement in C.

**SysYParser.g4**

```
parser gramar SysYParser;

options {
    tokenVoval = SysYLexer;
}
```

Next, you need to formally write the grammar rules for the SysY language. Did you notice that the grammar rules above look a bit "unfriendly"? For example:

```
AddExp -> MulExp | AddExp ('+' | '−') MulExp
```

When you see a grammar like this, you may wonder what kind of writing style this is. Actually, this grammar rule is not intended for ANTLR4. ANTLR's power lies in its ability to handle left recursion and precedence relationships itself (through the ordering of rules: the earlier a rule appears, the higher its precedence).

So, the next thing we need to do is something opposite to what you learned in class — **change it to left recursion**!

For example, we can rewrite part of the grammar above as follows, which is more intuitive and easier for later parse tree traversal:

```
exp : L_PAREN exp R_PAREN
   | lVal
   | number
   | IDENT L_PAREN funcRParams? R_PAREN
   | unaryOp exp
   | exp (MUL | DIV | MOD) exp
   | exp (PLUS | MINUS) exp

cond
   : exp
   | cond (LT | GT | LE | GE) cond
   | cond (EQ | NEQ) cond
   | cond AND cond
   | cond OR cond
   ;
```

Once you have finished writing the g4 files, you can run the following command to generate the lexical analyzer and parser code:

```
antlr4 -Dlanguage=Cpp -visitor -no-listener -o src/ SysYLexer.g4 SysYParser.g4
```

Alternatively, you can use the `Makefile` provided in the framework code to generate the lexical analyzer and parser. Just run the following command in the project root (pa3):

```
make antlr
```

At this point, your project structure should look like this:

```
pa3/
├── CMakeLists.txt                  # CMake file
├── Makefile                        # Makefile file
├── SysYLexer.g4                    # Lexical rule file
├── SysYParser.g4                   # Grammar rule file
├── antlr-4.13.1-complete.jar       # antlr jar package
├── include                         # Header files
│   └── SysYFormatter.h
├── src                             # Source files
│   ├── SysYFormatter.cpp
│   ├── SysYLexer.cpp
│   ├── SysYLexer.h
│   ├── SysYLexer.interp
│   ├── SysYLexer.tokens
│   ├── SysYParser.cpp
│   ├── SysYParser.h
│   ├── SysYParser.interp
│   ├── SysYParser.tokens
│   ├── SysYParserBaseVisitor.cpp
│   ├── SysYParserBaseVisitor.h
│   ├── SysYParserVisitor.cpp
│   ├── SysYParserVisitor.h
│   └── main.cpp
└── third_party                     # Third-party libraries
    └── antlr4-runtime
```

Now, let's officially begin the code formatting programming task. Completing Part 1 earns 25% of the total score for PA3. The Part 1 tests are relatively weak; passing all Part 1 test cases does not mean your g4 file is completely correct.

### Part 2: Code Formatting

In Part 2, you need to complete the code formatting task. The formatting requirements are as follows:

1. Comment rules:

   - You need to remove all comments and the `EOF` token from the source code

2. Newline rules:

   - Each statement (decl/stmt) occupies its own line
   - The left curly brace `{` follows the K&R style, i.e., it does not start a new line, and there is a space before `{`
   - For standalone code blocks, the left curly brace occupies its own line with no extra space before it
   - The right curly brace `}` starts a new line
   - Except for the first line, there is a blank line before each function
   - Each declaration statement occupies its own line, with no blank lines between declaration statements
   - All curly braces within a single declaration statement stay on the same line, even with nested braces (e.g., `{{1, 2, 3}, {1, 2, 3}}`;)

3. Indentation rules:

   - The initial (outermost) level requires no indentation
   - Each indentation level uses 2 spaces
   - Statements inside a block are indented by one level, i.e., each time you enter a block, indent by two spaces
   - Statements under `if`, `else`, `while`, etc. that are not wrapped in curly braces must also be indented by one level
   - For patterns like `else if (cond) block`, `else if` stays on the same line, the block's indentation remains unchanged, and the content inside the block is indented by one additional level

4. Space rules:

   - Add a space after the following keywords:

     ```
     const, int, void, if, else, while, return
     ```

     Note:

     ```
     return
     ```

     does not need a space when followed by a semicolon.

   - Binary operators have a space on both sides; note that comparison operators and some logical operators are also binary operators
   - Unary operators do not need spaces on either side
   - In function definitions, there is a space between the return type and the function name
   - Do not add trailing spaces at the end of lines
   - There is a space after a comma; that is, in cases with more than one item such as function parameters, function arguments, and initializer lists, the commas separating them are followed by a space, and there is no space before the comma
   - Apart from indentation, there will not be multiple consecutive spaces between two tokens

#### Sample Input

In this assignment, you are required to implement file input, i.e., obtain the input file via `./sysy_formatter <input_file>` and output the formatted result to standard output.

**Code before formatting**

```
const int a=1; int b= 2;
int arr[10]={1,2,3};

int plus(int x, int y) 
{
return x + y;
}

void print() {}

int main() 
{
  int c;
  {
    int  cond=1;
    if (cond == 1) 
    {
        c=a+b;
    } 
    else if (cond==2) 
    {
        c=a-b;
    }
    else c=a*b;
  }
  print();   return 0;
}
```

#### Sample Output

**Code after formatting**

```
const int a = 1;
int b = 2;
int arr[10] = {1, 2, 3};

int plus(int x, int y) {
  return x + y;
}

void print() {
}

int main() {
  int c;
  {
    int cond = 1;
    if (cond == 1) {
      c = a + b;
    }
    else if (cond == 2) {
      c = a - b;
    }
    else
      c = a * b;
  }
  print();
  return 0;
}
```

You need to implement a `SysYFormatter` class that inherits from the `SysYParserBaseVisitor` class and acts as a visitor for the parser. You also need to complete `main.cpp`: in the `main` function, create a `SysYFormatter` object, call its `visit` method, and pass in the parse tree.

#### Part 2 Guide

PA3's Part 2 involves a fair amount of code. Rather than implementing a code formatting tool, it is more accurate to say we are regenerating the code according to a specific format.

##### How to Use the Lexer and Parser: main.cpp

Use the ANTLR4-generated parsing results in `main.cpp`:

Include the header files:

```
#include "SysYLexer.h"
#include "SysYParser.h"
#include "SysYFormatter.h"
```

Bring in the namespace:

```
using namespace antlr4;
```

Create `SysYLexer` and `SysYParser` objects, obtain the parse tree, create a Visitor object and call its `visit` method:

**main.cpp**

```
std::ifstream stream;
stream.open(argv[1]);
ANTLRInputStream input(stream);   // create ANTLRInputStream object

SysYLexer lexer(&input);          // create SysYLexer object
CommonTokenStream tokens(&lexer); // create CommonTokenStream object
SysYParser parser(&tokens);       // create SysYParser object

tree::ParseTree* tree = parser.compUnit(); // obtain the parse tree

SysYFormatter formatter;
std::string formatted = std::any_cast<std::string>(formatter.visit(tree));
```

##### How to Traverse the Parse Tree: The Visitor Design Pattern

ANTLR4 has already generated the parse tree for you. You need to use the [Visitor design pattern](https://refactoringguru.cn/design-patterns/visitor) to traverse this parse tree and generate code.

##### The SysYFormatter Class

You need to define a `SysYFormatter` class yourself, inheriting from the `SysYParserBaseVisitor` class, and implement the specific `visit` methods. By default, the Visitor performs a depth-first traversal of the parse tree; you can override the base class methods to customize the traversal order.

**SysYFormatter.h**

```
class SysYFormatter : public SysYParserBaseVisitor {
  // more methods omitted
  std::any visitVarDecl(SysYParser::VarDeclContext *ctx) override;
  std::any visitVarDef(SysYParser::VarDefContext *ctx) override;
}
```

- Each grammar rule corresponds to a specific visit method, such as `visitVarDecl`; you need to override these functions to implement the printing of the parse tree.
- You need to define some variables/data structures to store the generated formatted code.

Here is a concrete `visitVarDecl` method; you can modify it according to your own design. The example code from the teaching assistant is only a reference:

**SysYFormatter.cpp**

```
// varDecl
//   : bType varDef (COMMA varDef)* SEMICOLON
//   ;
std::any SysYFormatter::visitVarDecl(SysYParser::VarDeclContext *ctx) {
  // you need to consider adding indentation
  visit(ctx->bType());
  // output a space

  bool isFirstVarDef = true;
  for (auto *def : ctx->varDef()) {
    if (!isFirstVarDef) {
      // output ", "
    }
    isFirstVarDef = false;
    visit(def);
  }

  // output a semicolon, or use ctx->SEMICOLON()->getText() to get the semicolon
  // output a newline
  return nullptr;
}
```

For more usage, please research the IDE's code completion, ANTLR4 documentation, or ask a large language model.

##### How to Handle Indentation

- You need to define a variable `indentLevel` that records the current indentation level. When visiting nodes such as `if` and `block`, increase the indentation level; after visiting the node, decrease the indentation level.
- You need to output the corresponding number of spaces according to the current indentation level.

### Building and Testing

PA3 uses CMake to build the project. You can also compile all the .cpp files yourself. The following uses CMake as an example; run these commands in the project root:

```
mkdir build
cd build
cmake ..
make -j4
```

At this point, an executable named `sysy_formatter` will be generated in the `build/` directory. Run `./sysy_formatter ../test.c` to run the code formatting tool.

Alternatively, you can configure modern programming tools such as CLion / VSCode to build and run via a GUI.

For PA3, 5 local test cases are provided. You can run `make test` in the `pa3` directory to visualize the test results.

Passing the local tests does not guarantee passing the automated grading tests. **When you fail a hidden test case, you need to design your own test cases for debugging.**

### Submission and Grading

Run `python package.py` in the project root (pa3/) to generate the ZIP archive for submission.

The expected structure of the archive is as follows:

```
project.zip
├── CMakeLists.txt                  # CMake file, preferably do not modify
├── SysYLexer.g4                    # Lexical rule file
├── SysYParser.g4                   # Grammar rule file
├── include                         # Header files
│   └── SysYFormatter.h
└── src                             # Source files
    ├── SysYFormatter.cpp
    ├── SysYLexer.cpp
    ├── SysYLexer.h
    ├── SysYLexer.interp
    ├── SysYLexer.tokens
    ├── SysYParser.cpp
    ├── SysYParser.h
    ├── SysYParser.interp
    ├── SysYParser.tokens
    ├── SysYParserBaseVisitor.cpp
    ├── SysYParserBaseVisitor.h
    ├── SysYParserVisitor.cpp
    ├── SysYParserVisitor.h
    └── main.cpp
```

After submitting, an automated grading system will build and test your project automatically. You may resubmit multiple times, and your highest score will be used as your final grade.

---

After completing PA3, you have basically learned how to use ANTLR4. The core of the final project is also to traverse the parse tree using the Visitor pattern to generate LLVM IR code. Of course, you still need to consider software design, type systems, symbol tables, basic block organization, and other details.

---

## Docker Virtual Environment Guide

This directory is set up to run inside the project's Docker environment.

### Starting and Entering the Container

```bash
docker-compose up -d
docker attach pa3
```

Switch to the pa3 directory:

```bash
cd root/pa3
```

### Subsequent Operations

- Stop the container: `docker-compose down`
- Restart the container: `docker-compose up -d` (dependencies are already installed; no need to reinstall after restart)
- After modifying the code locally, `/root/pa3` in the container syncs in real time; you can compile directly.

---

## Project Notes

This directory contains the completed implementation for PA3:

- `SysYLexer.g4` / `SysYParser.g4` — ANTLR4 grammar files for the SysY language
- `src/SysYFormatter.cpp` / `include/SysYFormatter.h` — the formatter implementation based on the ANTLR4 Visitor pattern
- `src/main.cpp` — program entry point that reads a source file via `./sysy_formatter <input_file>` and prints the formatted output
- `Makefile` — provides `make antlr` (regenerate parser code) and `make test` (run local tests)
- `CMakeLists.txt` — CMake build configuration
- `run-test.py` / `package.py` — test helper and packaging script that produces `project.zip` for submission