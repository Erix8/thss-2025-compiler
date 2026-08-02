# PA1: Lexical Analyzer Based on ANTLR4

## Assignment Description

In this assignment, you will use ANTLR4 to **independently implement** a lexical analyzer for SysY, a simplified C language.

### Part 1: Environment Setup

No strict requirements are imposed on the environment setup for this assignment, but Ubuntu 22.04 is recommended as your development system. Detailed guidance on operating system selection and environment configuration will be covered in the final project.

The following two methods are recommended for installing ANTLR4:

- **Method 1: Install via pip**

  ```
  pip install antlr4-tools
  ```

  This method is recommended if you want to get started quickly, avoid manually managing the `.jar` file, and plan to use Python for the final project.

- **Method 2: Manually download the `.jar` file** (using Ubuntu 22.04 as an example): ANTLR depends on Java, so you need to install a Java environment first.

  ```
  sudo apt-get update
  sudo apt-get install openjdk-11-jdk curl
  ```

  Download the antlr-4.13.1 jar package from the official website:

  ```
  sudo curl -L -o /usr/local/lib/antlr-4.13.1-complete.jar https://www.antlr.org/download/antlr-4.13.1-complete.jar
  ```

  Add the following lines to `~/.bashrc` or `~/.zshrc` to set environment variables and aliases:

  ```
  export CLASSPATH=/usr/local/lib/antlr-4.13.1-complete.jar:.
  alias antlr4='java -jar /usr/local/lib/antlr-4.13.1-complete.jar'
  ```

  This method strictly fixes the ANTLR version and is recommended if you plan to use C++ / Java for the final project.

### Part 2: Writing the g4 File

**ANTLR** (ANother Tool for Language Recognition) is a powerful open-source generator that supports generating lexical analyzers, parsers, and tree parsers. By defining grammar rules (in .g4 files), ANTLR can automatically generate parser code.

The following small example from the [ANTLR website](https://www.antlr.org/) introduces the usage of ANTLR and the structure of `.g4` files.

**Expr.g4**

```
grammar Expr;
prog:   (expr NEWLINE)* ;
expr:   expr ('*'|'/') expr
    |   expr ('+'|'-') expr
    |   INT
    |   '(' expr ')'
    ;
NEWLINE : [\r\n]+ ;
INT     : [0-9]+ ;
```

- The first line, `grammar Expr`, is a grammar name declaration. The `grammar` keyword declares that this is a grammar definition file, and `Expr` is the grammar name, which must match the file name.
- The following lines are a series of rules. The basic format of a rule is `ruleName: pattern`, where the first letter of a lexer rule name must be capitalized. For keywords and operators, writing rules is straightforward, for example:

  ```
  CONST : 'const';
  LE : '<=';
  ```

- The `prog` rule on the second line indicates that `prog` can match zero or more `expr NEWLINE` sequences; `(expr NEWLINE)*` means that the pattern of an `expr` followed by a newline can repeat zero or more times.
- The `expr` rule starting on the third line is a recursively defined expression rule with four possible matches:
  - `expr ('*'|'/') expr`: multiplication or division expression (higher priority); the vertical bar means "or"
  - `expr ('+'|'-') expr`: addition or subtraction expression (lower priority)
  - `INT`: integer constant
  - `'(' expr ')'`: parenthesized expression
- From the eighth line onwards are the lexer rules, which are the focus of this assignment. The `NEWLINE` rule matches one or more carriage return `(\r)` or newline `(\n)` characters. The `INT` rule matches one or more digit characters, where `[0-9]` denotes the range of digits 0 to 9.

In addition, for complex components of a programming language, you can first define some `fragment` rules, which do not generate standalone tokens themselves but can be used to define reusable lexer rule fragments. For example:

```
fragment digit : [0-9]; // fragment rule, can only be referenced by other rules

INT : digit+;           // use fragment to define an integer
```

Now that you have a basic understanding of ANTLR g4 files, read the following lexical rules of the simplified C language and complete the g4 file for lexical analysis. You are required to write the rules for `IDENT`, `INTEGER_CONST`, and `MULTILINE_COMMENT` yourself. Your file must be named `SysYLexer.g4`, and its first line must be `lexer grammar SysYLexer;`.

The lexical rules are as follows. Note that the rule names in your g4 file must match the rules below exactly:

**SysY Lexical Rules**

```
CONST -> 'const';

INT -> 'int';

VOID -> 'void';

IF -> 'if';

ELSE -> 'else';

WHILE -> 'while';

BREAK -> 'break';

CONTINUE -> 'continue';

RETURN -> 'return';

PLUS -> '+';

MINUS -> '-';

MUL -> '*';

DIV -> '/';

MOD -> '%';

ASSIGN -> '=';

EQ -> '==';

NEQ -> '!=';

LT -> '<';

GT -> '>';

LE -> '<=';

GE -> '>=';

NOT -> '!';

AND -> '&&';

OR -> '||';

L_PAREN -> '(';

R_PAREN -> ')';

L_BRACE -> '{';

R_BRACE -> '}';

L_BRACKT -> '[';

R_BRACKT -> ']';

COMMA -> ',';

SEMICOLON -> ';';

IDENT : starts with an underscore or letter, and contains only underscores, uppercase/lowercase English letters, and digits
   ;

INTEGER_CONST : numeric constant, including decimal numbers, octal numbers starting with 0, and hexadecimal numbers starting with 0x or 0X
   ;

WS
   -> [ \r\n\t]+
   ;

LINE_COMMENT
   -> '//' .*? '\n'
   ;

MULTILINE_COMMENT : same as standard C, starts with '/*' and ends with '*/'
   ;
```

**Note: Your lexical analyzer does not need to output any comment-related content.**

### Part 3: Generating the Lexical Analyzer

The task of PA1 is quite simple: you only need to run the following commands to test whether your g4 file is written correctly:

```
antlr4 SysYLexer.g4
javac SysYLexer.java
java org.antlr.v4.gui.TestRig SysYLexer tokens -tokens
```

When you input the following program:

```
int main() {
    int a1 = 1;
    int _b = 2;
    c = (a1 + _b) * 0x3f; 
    return c;
}
```

Your lexical analyzer should produce the following output:

```
[@0,0:2='int',<'int'>,1:0]
[@1,4:7='main',<IDENT>,1:4]
[@2,8:8='(',<'('>,1:8]
[@3,9:9=')',<')'>,1:9]
[@4,11:11='{',<'{'>,1:11]
[@5,17:19='int',<'int'>,2:4]
[@6,21:22='a1',<IDENT>,2:8]
[@7,24:24='=',<'='>,2:11]
[@8,26:26='1',<INTEGER_CONST>,2:13]
[@9,27:27=';',<';'>,2:14]
[@10,33:35='int',<'int'>,3:4]
[@11,37:38='_b',<IDENT>,3:8]
[@12,40:40='=',<'='>,3:11]
[@13,42:42='2',<INTEGER_CONST>,3:13]
[@14,43:43=';',<';'>,3:14]
[@15,49:49='c',<IDENT>,4:4]
[@16,51:51='=',<'='>,4:6]
[@17,53:53='(',<'('>,4:8]
[@18,54:55='a1',<IDENT>,4:9]
[@19,57:57='+',<'+'>,4:12]
[@20,59:60='_b',<IDENT>,4:14]
[@21,61:61=')',<')'>,4:16]
[@22,63:63='*',<'*'>,4:18]
[@23,65:68='0x3f',<INTEGER_CONST>,4:20]
[@24,69:69=';',<';'>,4:24]
[@25,76:81='return',<'return'>,5:4]
[@26,83:83='c',<IDENT>,5:11]
[@27,84:84=';',<';'>,5:12]
[@28,86:86='}',<'}'>,6:0]
[@29,88:87='<EOF>',<EOF>,7:0]
```

You may also write your own application to output the token stream.

### Code and Testing

No framework code is provided for this assignment. You need to create your own `SysYLexer.g4` file to complete the assignment and write your own test cases to verify the correctness of your lexical analyzer. A set of SysY test cases is used to test the correctness of the lexical analysis. You do not need to implement C lexical rules beyond those listed above. This assignment requires approximately 50 lines of code.

### Submission and Grading

**Submit your code as follows:**

1. **Code requirements**: Submit a ZIP file. The ZIP file must contain only the single file `SysYLexer.g4`, with no subfolders.

   The project structure should be:

   ```
   project.zip
   └── SysYLexer.g4
   ```

2. **Feedback**: After submitting, an automated grading system will build and test your project automatically. You may resubmit multiple times, and your highest score will be used as your final grade.

---

## Local Testing Guide

### Fixing the Missing .jar Package

- When following the command-line test steps, the second command may report an error indicating that the ANTLR jar package path is missing. In that case, download the jar package and specify the path explicitly:

  ```bash
  # Download the ANTLR4 jar package (version 4.13.1 is recommended, matching the assignment requirement)
  curl -O https://www.antlr.org/download/antlr-4.13.1-complete.jar
  ```

- When compiling, you need to specify the classpath (i.e., add the ANTLR jar package to the class path):

  ```bash
  javac -cp "antlr-4.13.1-complete.jar:." SysYLexer.java
  ```

- The classpath also needs to be specified when running the test:

  ```bash
  java -cp "antlr-4.13.1-complete.jar:." org.antlr.v4.gui.TestRig SysYLexer tokens -tokens
  ```

  You can write `.sy` files for testing, as described in the next section.

### Writing Test Files

- In the final test step, you can write a `.sy` file in advance and append the file path to the command line. The example below assumes a `test.sy` file is written in the project root:

  ```bash
  java -cp "antlr-4.13.1-complete.jar:." org.antlr.v4.gui.TestRig SysYLexer tokens -tokens test.sy
  ```

- An example test file is shown below, which covers most of the basic test cases in a fairly complete way:

  ```c
  // 单行注释：测试关键字、标识符、十进制整数
  const int func_main(int _a, 0b101 /* 多行注释：八进制0123、十六进制0Xabc */) {
      int b_2 = 123;          // 十进制整数 + 下划线结尾的标识符
      int c = 0123;           // 八进制整数（0开头，仅含0-7）
      int d = 0x45F;          // 十六进制整数（0x开头，含a-f）
      int e = 0X678;          // 十六进制整数（0X开头，大写）
      
      // 测试所有运算符和比较符
      if (a == 0 && b != 1) { // IF关键字 + EQ(==) + AND(&&) + NEQ(!=)
          if (c < 2 || d > 3) { // OR(||) + LT(<) + GT(>)
              if (e <= 4 || f >= 5) { // LE(<=) + GE(>=)
                  break;      // BREAK关键字
              }
          }
      }
      
      // 测试循环和赋值
      while (a < 10) {        // WHILE关键字
          a = a + 1;          // ASSIGN(=) + PLUS(+)
          if (a % 2 == 0) {   // MOD(%)
              continue;       // CONTINUE关键字
          }
      }
      
      // 测试乘法、除法和返回值
      int res = (a * b) / 2;  // MUL(*) + DIV(/) + 括号
      return res;             // RETURN关键字
  }

  /* 多行注释：
     1. 验证多行注释被完全过滤
     2. 注释中包含关键字（如int、const）不会被识别
  */
  ```

  > Note: The comments in the test file above are intentionally kept in the original text because the expected token output below is generated from this exact input.

- If you obtain the following output, the basic tests pass:

  ```bash
  [@0,24:28='const',<'const'>,2:0]
  [@1,30:32='int',<'int'>,2:6]
  [@2,34:42='func_main',<IDENT>,2:10]
  [@3,43:43='(',<'('>,2:19]
  [@4,44:46='int',<'int'>,2:20]
  [@5,48:49='_a',<IDENT>,2:24]
  [@6,50:50=',',<','>,2:26]
  [@7,52:52='0',<INTEGER_CONST>,2:28]
  [@8,53:56='b101',<IDENT>,2:29]
  [@9,86:86=')',<')'>,2:62]
  [@10,88:88='{',<'{'>,2:64]
  [@11,94:96='int',<'int'>,3:4]
  [@12,98:100='b_2',<IDENT>,3:8]
  [@13,102:102='=',<'='>,3:12]
  [@14,104:106='123',<INTEGER_CONST>,3:14]
  [@15,107:107=';',<';'>,3:17]
  [@16,143:145='int',<'int'>,4:4]
  [@17,147:147='c',<IDENT>,4:8]
  [@18,149:149='=',<'='>,4:10]
  [@19,151:154='0123',<INTEGER_CONST>,4:12]
  [@20,155:155=';',<';'>,4:16]
  [@21,191:193='int',<'int'>,5:4]
  [@22,195:195='d',<IDENT>,5:8]
  [@23,197:197='=',<'='>,5:10]
  [@24,199:203='0x45F',<INTEGER_CONST>,5:12]
  [@25,204:204=';',<';'>,5:17]
  [@26,240:242='int',<'int'>,6:4]
  [@27,244:244='e',<IDENT>,6:8]
  [@28,246:246='=',<'='>,6:10]
  [@29,248:252='0X678',<INTEGER_CONST>,6:12]
  [@30,253:253=';',<';'>,6:17]
  [@31,311:312='if',<'if'>,9:4]
  [@32,314:314='(',<'('>,9:7]
  [@33,315:315='a',<IDENT>,9:8]
  [@34,317:318='==',<'=='>,9:10]
  [@35,320:320='0',<INTEGER_CONST>,9:13]
  [@36,322:323='&&',<'&&'>,9:15]
  [@37,325:325='b',<IDENT>,9:18]
  [@38,327:328='!=',<'!='>,9:20]
  [@39,330:330='1',<INTEGER_CONST>,9:23]
  [@40,331:331=')',<')'>,9:24]
  [@41,333:333='{',<'{'>,9:26]
  [@42,381:382='if',<'if'>,10:8]
  [@43,384:384='(',<'('>,10:11]
  [@44,385:385='c',<IDENT>,10:12]
  [@45,387:387='<',<'<'>,10:14]
  [@46,389:389='2',<INTEGER_CONST>,10:16]
  [@47,391:392='||',<'||'>,10:18]
  [@48,394:394='d',<IDENT>,10:21]
  [@49,396:396='>',<'>'>,10:23]
  [@50,398:398='3',<INTEGER_CONST>,10:25]
  [@51,399:399=')',<')'>,10:26]
  [@52,401:401='{',<'{'>,10:28]
  [@53,441:442='if',<'if'>,11:12]
  [@54,444:444='(',<'('>,11:15]
  [@55,445:445='e',<IDENT>,11:16]
  [@56,447:448='<=',<'<='>,11:18]
  [@57,450:450='4',<INTEGER_CONST>,11:21]
  [@58,452:453='||',<'||'>,11:23]
  [@59,455:455='f',<IDENT>,11:26]
  [@60,457:458='>=',<'>='>,11:28]
  [@61,460:460='5',<INTEGER_CONST>,11:31]
  [@62,461:461=')',<')'>,11:32]
  [@63,463:463='{',<'{'>,11:34]
  [@64,500:504='break',<'break'>,12:16]
  [@65,505:505=';',<';'>,12:21]
  [@66,536:536='}',<'}'>,13:12]
  [@67,546:546='}',<'}'>,14:8]
  [@68,552:552='}',<'}'>,15:4]
  [@69,578:582='while',<'while'>,18:4]
  [@70,584:584='(',<'('>,18:10]
  [@71,585:585='a',<IDENT>,18:11]
  [@72,587:587='<',<'<'>,18:13]
  [@73,589:590='10',<INTEGER_CONST>,18:15]
  [@74,591:591=')',<')'>,18:17]
  [@75,593:593='{',<'{'>,18:19]
  [@76,622:622='a',<IDENT>,19:8]
  [@77,624:624='=',<'='>,19:10]
  [@78,626:626='a',<IDENT>,19:12]
  [@79,628:628='+',<'+'>,19:14]
  [@80,630:630='1',<INTEGER_CONST>,19:16]
  [@81,631:631=';',<';'>,19:17]
  [@82,673:674='if',<'if'>,20:8]
  [@83,676:676='(',<'('>,20:11]
  [@84,677:677='a',<IDENT>,20:12]
  [@85,679:679='%',<'%'>,20:14]
  [@86,681:681='2',<INTEGER_CONST>,20:16]
  [@87,683:684='==',<'=='>,20:18]
  [@88,686:686='0',<INTEGER_CONST>,20:21]
  [@89,687:687=')',<')'>,20:22]
  [@90,689:689='{',<'{'>,20:24]
  [@91,715:722='continue',<'continue'>,21:12]
  [@92,723:723=';',<';'>,21:20]
  [@93,754:754='}',<'}'>,22:8]
  [@94,760:760='}',<'}'>,23:4]
  [@95,790:792='int',<'int'>,26:4]
  [@96,794:796='res',<IDENT>,26:8]
  [@97,798:798='=',<'='>,26:12]
  [@98,800:800='(',<'('>,26:14]
  [@99,801:801='a',<IDENT>,26:15]
  [@100,803:803='*',<'*'>,26:17]
  [@101,805:805='b',<IDENT>,26:19]
  [@102,806:806=')',<')'>,26:20]
  [@103,808:808='/',<'/'>,26:22]
  [@104,810:810='2',<INTEGER_CONST>,26:24]
  [@105,811:811=';',<';'>,26:25]
  [@106,842:847='return',<'return'>,27:4]
  [@107,849:851='res',<IDENT>,27:11]
  [@108,852:852=';',<';'>,27:14]
  [@109,879:879='}',<'}'>,28:0]
  [@110,943:942='<EOF>',<EOF>,33:2]