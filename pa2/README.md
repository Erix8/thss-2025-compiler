# PA2: Handwritten Lexical Analyzer

## Assignment Description

In PA1, you learned how to write ANTLR4 g4 files and used ANTLR4 to automatically generate a lexical analyzer. In this assignment, you will implement a simple lexical analyzer yourself in C++.

Why write a lexical analyzer by hand?

You may wonder: since PA1 already showed us how to automatically generate a lexical analyzer, why write one by hand? In fact, writing a lexical analyzer by hand is not complicated, and a handwritten lexical analyzer can be optimized for specific scenarios. In compilers such as gcc, developers still choose to write their own lexical analyzers.

Before starting this assignment, make sure you have set up a C++17 development environment (CMake is required; VSCode or CLion is recommended as the IDE). You will also need Python 3 to package your code into a ZIP archive for submission.

If you use Ubuntu 22.04, you can configure your environment as follows:

```
sudo apt update
sudo apt install build-essential cmake git python3
```

**To practice your programming skills, please do not use large language models to write the code directly**, but asking a large language model about C++17 syntax or the meaning of g4 files is allowed.

### Lexical Rule Description

To reduce the workload, we have chosen a set of lexical rules adapted from the Dragon Book, **DragonLexerGrammar**, as the lexical rules to be analyzed in this assignment. The lexical rules of DragonLexer are given below in the form of a g4 file.

**DragonLexerGrammar.g4**

```
lexer grammar DragonLexerGrammar;

WS : [ \t\r\n]+ -> skip;

IF : 'if' ;
ELSE : 'else' ;
ID : LETTER (LETTER | DIGIT)* ;

INT : DIGITS ;

EQ : '=' ;
NE : '<>' ;
LT : '<' ;
LE : '<=' ;
GT : '>' ;
GE : '>=' ;

DOT : '.' ;
POS : '+' ;
NEG : '-' ;
SQUOTE : '\'' ;

REAL : DIGITS ('.' DIGITS)? ;
SCI : DIGITS ('.' DIGITS)? ([eE] [+-]? DIGITS)? ;

fragment DIGIT :  [0-9] ;
fragment DIGITS : [0-9] ('\''? [0-9])* ;
fragment LETTER : [a-zA-Z] ;
```

**Note**: When multiple rules can match, ANTLR4 chooses the rule defined first. For example, `123` is recognized as `INT` rather than `SCI`. Your lexical analyzer must follow the same principle. In addition, the lexical analyzer should always try to match the longest possible string.

### Input and Output Requirements

The program input is a piece of source code conforming to the DragonLexerGrammar lexical rules. You need to output the lexical analysis result to standard output (stdout), with each token on its own line in the format:

```
TOKEN_TYPE TOKEN_TEXT at Line line_number.
```

This part has already been implemented in the framework code; you do not need to modify it. Input and output use standard input/output, and trailing whitespace and the trailing newline are ignored.

#### Sample Input

```
123
0543
123+xyz
3<=4
3abc3
123.45E-67
123.45-67
123.45E-
123'123'
123.4'56
```

#### Sample Output

```
INT 123 at Line 1.
INT 0543 at Line 2.
INT 123 at Line 3.
PLUS + at Line 3.
IDENT xyz at Line 3.
INT 3 at Line 4.
LE <= at Line 4.
INT 4 at Line 4.
INT 3 at Line 5.
IDENT abc3 at Line 5.
SCI 123.45E-67 at Line 6.
REAL 123.45 at Line 7.
MINUS - at Line 7.
INT 67 at Line 7.
REAL 123.45 at Line 8.
IDENT E at Line 8.
MINUS - at Line 8.
INT 123'123 at Line 9.
SQUOTE ' at Line 9.
REAL 123.4'56 at Line 10.
```

### Part 1: Framework Code Overview

You need to use `git` to obtain the framework code for this assignment. The specific steps are as follows:

**Method 1**:

- Visit the course repository, click the fork button in the top-right corner, and create a repository with the same name.
- Clone your forked repository: `git clone https://github.com/YourName/your-repo.git`
- In the project root, run `cd pa2` to enter this assignment's directory.

Note: Please do not make your assignment code public before the assignment ends, i.e., you should not push your code to a public repository.

**Method 2**:

Create your own repository (if created on GitHub, set its permission to private). Then execute the following commands:

```
git clone <YourRepo> # if created on GitHub

git remote add upstream <course-repo-url>

git fetch upstream
git merge upstream/main --allow-unrelated-histories

git push origin main
```

In the framework code, the `main` function is the entry point of the whole program. It passes the user's input program to the lexical analyzer `lexer` for analysis, then reads one token at a time and outputs the token type, token text, and the line number.

**main.cpp**

```
int main() {
  std::ostringstream ss;
  ss << std::cin.rdbuf();
  std::string input = ss.str();

  DragonLexer lexer(input);
  while (true) {
    Token t = lexer.nextToken();
    if (t.type == TokenType::WS) {
      continue;
    } else if (t.type == TokenType::EOF_T) {
      break;
    } else {
      std::string typ = tokenTypeToString(t.type);
      std::cout << typ << " " << t.text << " at Line " << t.line << "." << std::endl;
    }
  }
  return 0;
}
```

- `Token.hpp` and `Token.cpp` define all token types and the corresponding strings for each token. When you need to add a new token type, you must modify these two files.
- `KeywordTable.hpp` and `KeywordTable.cpp` store the keywords in the lexical rules. You need to call the methods of the `KeywordTable` class to distinguish keywords from ordinary variable names.
- In `Lexer.hpp` and `Lexer.cpp`, the `Lexer` class is the base class of the lexical analyzer. It stores information such as the current processing position, current character, and line number, and provides the pure virtual function `nextToken() -> Token`, which is implemented by derived classes.
- `DragonLexer.hpp` and `DragonLexer.cpp` implement the concrete lexical analyzer for this assignment, responsible for parsing each lexical unit.

The framework code can parse more lexical rules than described in the `DragonLexerGrammar.g4` file. You can carefully read the framework code to understand how its design supports software extensibility.

### Part 2: Completing the Lexical Analyzer

In this task, you first need to add a token type that is not implemented in the framework code to `Token.hpp` and `Token.cpp`: `SQUOTE` (single quote).

Next, you need to complete the two files `Lexer.cpp` and `DragonLexer.cpp`. You may modify other files in the framework code, but please make sure not to change the input/output format.

We have added `TODO` comments where you need to write code. If you use VSCode, you can install the **TODO Highlight** plugin to view the TODOs. This assignment requires approximately 120 lines of code.

### Building and Testing

PA2 uses CMake to build the project. You can also compile all the .cpp files yourself. The following uses CMake as an example; run these commands in the project root:

```
mkdir build
cd build
cmake ..
make -j4
```

At this point, an executable named `dragon_lexer` or `dragon_lexer.exe` (Windows) will be generated in the `build/` directory. Run `./dragon_lexer` to run the lexical analyzer.

Alternatively, you can configure modern programming tools such as CLion / VSCode to build and run via a GUI.

For PA2, only the sample above is provided, and no concrete test data is given; you need to write your own test cases for testing.

### Submission and Grading

Run `python package.py` in the project root to generate the ZIP archive for submission.

The expected structure of the archive is as follows:

```
project.zip
├── CMakeLists.txt
└── src
    ├── DragonLexer.cpp
    ├── DragonLexer.hpp
    ├── KeywordTable.cpp
    ├── KeywordTable.hpp
    ├── Lexer.cpp
    ├── Lexer.hpp
    ├── Token.cpp
    ├── Token.hpp
    └── main.cpp
```

After submitting, an automated grading system will build and test your project automatically. You may resubmit multiple times, and your highest score will be used as your final grade.

---

## Project Notes

This directory contains the completed implementation for PA2:

- `src/DragonLexer.cpp` / `src/DragonLexer.hpp` — the concrete lexical analyzer for the DragonLexerGrammar rules
- `src/Lexer.cpp` / `src/Lexer.hpp` — the lexical analyzer base class
- `src/Token.cpp` / `src/Token.hpp` — token type definitions and string conversion
- `src/KeywordTable.cpp` / `src/KeywordTable.hpp` — keyword lookup table
- `src/main.cpp` — program entry point that reads input and prints the token stream
- `CMakeLists.txt` — CMake build configuration
- `package.py` — packaging script that produces `project.zip` for submission