# PA5 · Assembly Basics ⚙️

Three standalone **32-bit x86 assembly** exercises, using MASM32 and C runtime output.

## ✨ Features

- Adds and multiplies two integers, storing the results in memory.
- Uses `TYPE` to compute variable sizes in bytes.
- Combines `LENGTHOF` and `TYPE` to compute an array's total size.

## 🚀 Build and run

Requires **Windows and the [MASM32 SDK](https://www.masm32.com/download.htm)**. See the [shared environment setup](../README.md#windows-assembly-setup) for Visual Studio configuration. Each `.asm` file is a separate program with its own `main`.

For a command-line build, open **Command Prompt (`cmd.exe`)** in `pa5/` and run the following, adjusting the SDK path if needed:

```bat
set "INCLUDE=C:\masm32\include;%INCLUDE%"
set "LIB=C:\masm32\lib;%LIB%"
C:\masm32\bin\ml.exe /c /coff /Cp 1.asm
C:\masm32\bin\link.exe /SUBSYSTEM:CONSOLE 1.obj
```

Replace `1.asm` / `1.obj` with `2.asm` / `2.obj` or `3.asm` / `3.obj` to build the other tasks. The sources already declare `msvcrt.lib`; Irvine32 is not required.

## 🧪 Try it

Run the generated executable from the same terminal:

```bat
1.exe
```

It prints `11 30` for `5 + 6` and `5 * 6`. After building the other tasks, `2.exe` prints `4 2 1`, and `3.exe` prints `40`. No input is needed.

Run from a terminal or set a debugger breakpoint to inspect results before the window closes.

## 🧭 Key files

- [1.asm](./1.asm) — integer addition and multiplication.
- [2.asm](./2.asm) — sizes of `DWORD`, `SWORD`, and `BYTE` variables.
- [3.asm](./3.asm) — total size of a 20-element `WORD` array.
