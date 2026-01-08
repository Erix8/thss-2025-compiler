# PA6: 汇编练习 II

## Soft Deadline

**2026 年 1 月 15 日 23：59**

本次作业为选做作业。

## 实验描述

你需要完成下面三个汇编小练习，并提交到 GradeScope 上。

## Task 1 显示过程参数

写一个名称为`ShowParams`的过程，使其能够显示**调用`ShowParams`的过程**的运行时栈（run-time stack）中32位参数的**地址**和**十六进制数值**。

例如，假设我们有以下语句调用了`MySample`，并且传递了三个参数：

```
INVOKE MySample, 1234h, 5000h, 6543h
```

`MySample`内部用以下方法调用了`ShowParams`：

```
MySample PROC first:DWORD, second:DWORD, third:DWORD
paramCount = 3
INVOKE ShowParams, paramCount
```

ShowParams应当以以下格式进行输出：（地址数字仅供参考，但是你输出的地址码之间应差值为4）

```
Address 0012FF80 = 00001234
Address 0012FF84 = 00005000
Address 0012FF88 = 00006543
```

在你提交的代码中，应当包含`ShowParams`过程及上述调用`ShowParams`的示例代码。

## Task 2 字符串连接

写一个名为`Str_concat`的过程，把源字符串（sourceStr）连接在目标字符串（targetStr）之后（调用该过程时，会保证目标字符串中有足够的空间容纳源字符串；实现`Str_concat`时不能调用`sprintf`等字符串处理的C语言库函数以及Irvine提供的`Str_copy`等字符串操作函数）。传递的参数是指向源字符串和目标字符串的指针（请注意，0是字符串结束标志）。下面是一个可能的调用示例：

```
.data
targetStr BYTE "ABCDE",10 DUP(0)
sourceStr BYTE "FGH",0
.code
INVOKE Str_concat, ADDR targetStr, ADDR sourceStr
```

提交的代码中，应当包含`Str_concat`过程及上述调用`Str_concat`的示例代码，要求按顺序分别输出源字符串、目的字符串和连接得到的字符串结果，每个占一行（可以使用 printf 函数进行输出，调用 printf 的语句请勿放在 Str_concat 过程中）。

## Task 3 数组低8位冒泡排序

用汇编程序设计语言实现针对 WORD 数组的`BubbleSort`过程，将该 WORD 数组按照每个元素低八位的大小从小到大的顺序进行排序（即：将数组中每个元素的低8位取出，当作一个无符号整数，作为数组原始元素大小的判断标准）。要求在 BubbleSort 过程中存在一个变量，在内层循环中如果一对值进行了交换，则把该变量置 1，如果在某一遍处理后发现没有交换任何数值，则退出排序过程。调用 BubbleSort 时会传入数组的地址与长度作为参数。

程序需支持在终端动态输入数据

### 输入格式

第一行输入一个整数 , 表示数组中数的个数

随后输入 个整数作为数组元素，数组元素用空格或换行符分隔。

### 输出格式

程序执行后需输出排序后的数组内容，数字间用空格隔开。程序应根据低 8 位排序规则输出处理后的结果。

### 输入样例

```
5 100 100 257 1 2
```

### 输出样例

```
257 1 2 100 100
```

## 注意事项

1. 写代码时，无需每个任务都从头开始创建新解决方案和新项目进行配置。可以直接复制整个解决方案文件夹（包含.sln文件的文件夹）并双击.sln文件打开新的解决方案，直接在里面修改代码即可。
2. 请勿在提交的程序中使用`system pause`、额外的`scanf`、`WaitMsg`等方式阻止程序正常结束，如果需要运行程序并查看结果，可以在命令行中执行exe文件。
3. 安装masm32之后，可以在`masm32\include\msvcrt.inc`中找到一些 C / C++ 中常用的函数（如`crt_printf`、`crt_sprintf`），代码中`include msvcrt.inc`并`includelib msvcrt.lib`即可通过invoke的方式调用这些函数。
4. 只需输出题目中要求的输出内容，请勿输出其他内容（包括所有提示语句）。

### 提交与评分

将1~3题的源代码文件(.asm)打成压缩包提交，每个文件以题目序号命名（1.asm、2.asm……）。这些题目作答时请使用课上学到的指令或者伪指令，请勿直接将结果固定编码在代码中并输出。

压缩包预期的结构如下， 注意不要有子文件夹：

```
project.zip
├── 1.asm
├── 2.asm
└── 3.asm
```

提交后耐心等待自动评分结果，Online Judge 会构建 Docker 对你项目进行自动测试。你可以多次提交你的代码，请注意 GradeScope 可以选择你的历史提交分数，你应当选择你的历史最高分作为成绩。