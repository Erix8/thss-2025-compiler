# PA6: Assembly Exercises II

This assignment is optional.

## Assignment Description

You need to complete the following three assembly exercises and submit them.

## Task 1: Display Procedure Parameters

Write a procedure named `ShowParams` that can display the **addresses** and **hexadecimal values** of the 32-bit parameters on the run-time stack of the procedure that calls `ShowParams`.

For example, suppose we have the following statements that call `MySample` with three parameters:

```
INVOKE MySample, 1234h, 5000h, 6543h
```

`MySample` calls `ShowParams` internally in the following way:

```
MySample PROC first:DWORD, second:DWORD, third:DWORD
paramCount = 3
INVOKE ShowParams, paramCount
```

`ShowParams` should output in the following format: (the address numbers are for reference only, but the address codes you output should differ by 4)

```
Address 0012FF80 = 00001234
Address 0012FF84 = 00005000
Address 0012FF88 = 00006543
```

Your submitted code should include the `ShowParams` procedure and the example code described above that calls `ShowParams`.

## Task 2: String Concatenation

Write a procedure named `Str_concat` that concatenates the source string (sourceStr) after the target string (targetStr). (When the procedure is called, it is guaranteed that the target string has enough space to hold the source string; when implementing `Str_concat`, you cannot call string-handling C library functions such as `sprintf`, nor Irvine-provided string operations such as `Str_copy`.) The parameters passed are pointers to the source and target strings (note that 0 is the string terminator). A possible call example is as follows:

```
.data
targetStr BYTE "ABCDE",10 DUP(0)
sourceStr BYTE "FGH",0
.code
INVOKE Str_concat, ADDR targetStr, ADDR sourceStr
```

Your submitted code should include the `Str_concat` procedure and the example code described above that calls `Str_concat`. The output should print the source string, the destination string, and the concatenated result string in order, one per line (you may use the `printf` function for output, but the statement calling `printf` must not be placed inside the `Str_concat` procedure).

## Task 3: Bubble Sort on the Low 8 Bits of an Array

Implement a `BubbleSort` procedure in assembly for a WORD array, sorting the array in ascending order according to the magnitude of the low 8 bits of each element (i.e., take the low 8 bits of each element as an unsigned integer, and use it as the comparison criterion for the original elements). The `BubbleSort` procedure must contain a variable: if a pair of values is swapped in the inner loop, set this variable to 1; if a complete pass finds no swaps, exit the sorting procedure. When `BubbleSort` is called, the address and length of the array are passed as parameters.

The program must support dynamically entering data from the terminal.

### Input Format

The first line contains an integer, indicating the number of elements in the array.

Then `n` integers are entered as the array elements, separated by spaces or newlines.

### Output Format

After execution, the program must output the sorted array contents, with numbers separated by spaces. The program should output the processed result according to the low-8-bits sorting rule.

### Sample Input

```
5 100 100 257 1 2
```

### Sample Output

```
257 1 2 100 100
```

## Notes

1. When writing the code, you do not need to create a new solution and project from scratch for each task. You can directly copy the entire solution folder (the folder containing the `.sln` file) and double-click the `.sln` file to open the new solution, then modify the code directly in it.
2. Do not use `system pause`, extra `scanf`, `WaitMsg`, or similar methods in your submitted program to prevent the program from terminating normally. If you need to run the program and view the result, you can execute the exe file from the command line.
3. After installing masm32, you can find some commonly used C/C++ functions (such as `crt_printf`, `crt_sprintf`) in `masm32\include\msvcrt.inc`. Including `msvcrt.inc` and `includelib msvcrt.lib` in your code allows you to call these functions via `invoke`.
4. Only output the content required by the task; do not output anything else (including any prompt text).

### Submission and Grading

Package the source code files (.asm) of tasks 1–3 into an archive, with each file named after the task number (1.asm, 2.asm, ...). Please use the instructions or pseudo-instructions learned in class; do not hard-code the result directly in the code and output it.

The expected structure of the archive is as follows. Note that there should be no subfolders:

```
project.zip
├── 1.asm
├── 2.asm
└── 3.asm
```

After submitting, an automated grading system will build and test your project automatically. You may resubmit multiple times, and your highest score will be used as your final grade.

---

## Project Notes

This directory contains the completed exercises for PA6 (only Task 2 has been completed so far):

- `2.asm` — Task 2: `Str_concat` procedure that concatenates the source string after the target string
  - Uses `include msvcrt.inc` / `includelib msvcrt.lib` to call `crt_printf` for output
  - The `Str_concat` procedure finds the end of the target string and copies the source string (including the null terminator) onto it
  - The example data uses `targetStr BYTE "ABCDE", 10 DUP(0)` and `sourceStr BYTE "FGH", 0`
  - Output prints the source string, the destination string, and the concatenated result, one per line

Tasks 1 (ShowParams) and 3 (BubbleSort) have not been completed yet.