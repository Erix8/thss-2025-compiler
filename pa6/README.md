# PA6 · Assembly Procedures 🧵

An optional **32-bit x86 assembly** PA covering procedures and stack parameters. **Only Task 2, string concatenation, is implemented**; Task 1 (`ShowParams`) and Task 3 (low-byte bubble sort) remain unimplemented; their original assignment descriptions are preserved below.

## ✨ Features

- Implements `Str_concat` by locating the target string's terminator and copying the source bytes.
- Passes string pointers on the stack and writes a null terminator after the result.
- Prints the source, original target, and concatenated string using `crt_printf`.

The caller must provide enough space in the target buffer for both strings and the final null terminator.

## 🚀 Build and run

Requires **Windows and the [MASM32 SDK](https://www.masm32.com/download.htm)**. See the [shared environment setup](../README.md#windows-assembly-setup) for Visual Studio configuration.

For a command-line build, open **Command Prompt (`cmd.exe`)** in `pa6/` and run the following, adjusting the SDK path if needed:

```bat
set "INCLUDE=C:\masm32\include;%INCLUDE%"
set "LIB=C:\masm32\lib;%LIB%"
C:\masm32\bin\ml.exe /c /coff /Cp 2.asm
C:\masm32\bin\link.exe /SUBSYSTEM:CONSOLE 2.obj
```

The source already declares `msvcrt.lib`; Irvine32 is not required.

## 🧪 Try it

Run the generated executable from the same terminal:

```bat
2.exe
```

Expected output:

```text
FGH
ABCDE
ABCDEFGH
```

No input is needed. To try different strings, edit `sourceStr` / `targetStr` in the data section, keep enough spare buffer space, and rebuild.

## 🧭 Key files

- [2.asm](./2.asm) — `Str_concat`, example strings, and the program entry point.

## 📋 Unimplemented tasks

<details>
<summary>Task 1: Display Procedure Parameters (not implemented)</summary>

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

</details>

<details>
<summary>Task 3: Bubble Sort on the Low 8 Bits of an Array (not implemented)</summary>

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

</details>
