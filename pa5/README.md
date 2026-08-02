# PA5: Assembly Exercises I

## Assignment Description

You need to complete the following three assembly exercises and submit them.

## Task 1

Compute `varA + varB` and `varA * varB` respectively, store the results in `sum` and `product`, and output them (separated by a space):

```
varA dword 5
varB dword 6
sum DWORD 0
product DWORD 0
```

## Task 2

Compute the number of bytes of the following three variables respectively, and output them (separated by a space):

```
vala dword 0h
valb sword 0h
valc byte 0h
```

## Task 3

Write a single statement to compute the number of bytes contained in the following array, and output it:

```
myArray WORD 20 DUP(?)
```

## Notes

1. When writing the code, you do not need to create a new solution and project from scratch for each task. You can directly copy the entire solution folder (the folder containing the `.sln` file) and double-click the `.sln` file to open the new solution, then modify the code directly in it.
2. Do not use `system pause`, extra `scanf`, `WaitMsg`, or similar methods in your submitted program to prevent the program from terminating normally. If you need to run the program and view the result, you can execute the exe file from the command line.
3. After installing masm32, you can find some commonly used C/C++ functions (such as `crt_printf`, `crt_sprintf`) in `masm32\include\msvcrt.inc`. Including `msvcrt.inc` and `includelib msvcrt.lib` in your code allows you to call these functions via `invoke`.
4. Only output the content required by the task; do not output anything else (including any prompt text).
5. Assembly environment configuration and example code can be found in the course materials.

### Submission and Grading

Package the source code files (.asm) of tasks 1–3 into an archive, with each file named after the task number (1.asm, 2.asm, ...). Please use the instructions or pseudo-instructions learned in class; do not hard-code the result directly in the code and output it.

The expected structure of the archive is as follows:

```
project.zip
├── 1.asm
├── 2.asm
└── 3.asm
```

After submitting, an automated grading system will build and test your project automatically. You may resubmit multiple times, and your highest score will be used as your final grade.

---

## Project Notes

This directory contains the completed assembly exercises for PA5:

- `1.asm` — Task 1: computes `varA + varB` and `varA * varB`, stores results in `sum` and `product`, and outputs them
- `2.asm` — Task 2: computes and outputs the number of bytes of `vala` (dword), `valb` (sword), and `valc` (byte)
- `3.asm` — Task 3: computes and outputs the number of bytes contained in `myArray WORD 20 DUP(?)`

The exercises use the MASM32 assembly environment and the `crt_printf` function from `msvcrt.inc` for output.