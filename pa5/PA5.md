# PA5: 汇编练习 I

## Soft Deadline

**2025 年 12 月 31 日 23：59**

## 实验描述

你需要完成下面三个汇编小练习，并提交到 GradeScope 上。

## Task 1

分别计算`varA + varB`，`varA * varB`，结果分别保存至`sum`和`product`中，并输出（用空格隔开）：

```
varA dword 5
varB dword 6
sum DWORD 0
product DWORD 0
```

## Task 2

分别计算如下三个变量的字节数，并输出（用空格隔开）：

```
vala dword 0h
valb sword 0h
valc byte 0h
```

## Task 3

编写一条语句计算下面数组所包含的字节数，并输出：

```
myArray WORD 20 DUP(?)
```

## 注意事项

1. 写代码时，无需每个任务都从头开始创建新解决方案和新项目进行配置。可以直接复制整个解决方案文件夹（包含.sln文件的文件夹）并双击.sln文件打开新的解决方案，直接在里面修改代码即可。
2. 请勿在提交的程序中使用`system pause`、额外的`scanf`、`WaitMsg`等方式阻止程序正常结束，如果需要运行程序并查看结果，可以在命令行中执行exe文件。
3. 安装masm32之后，可以在`masm32\include\msvcrt.inc`中找到一些 C / C++ 中常用的函数（如`crt_printf`、`crt_sprintf`），代码中`include msvcrt.inc`并`includelib msvcrt.lib`即可通过invoke的方式调用这些函数。
4. 只需输出题目中要求的输出内容，请勿输出其他内容（包括所有提示语句）。
5. 汇编环境配置以及示例代码见网络学堂课程材料。

### 提交与评分

将1~3题的源代码文件(.asm)打成压缩包提交，每个文件以题目序号命名（1.asm、2.asm……）。这些题目作答时请使用课上学到的指令或者伪指令，请勿直接将结果固定编码在代码中并输出。

压缩包预期的结构如下：

```
project.zip
├── 1.asm
├── 2.asm
└── 3.asm
```

提交后耐心等待自动评分结果，Online Judge 会构建 Docker 对你项目进行自动测试。你可以多次提交你的代码，请注意 GradeScope 可以选择你的历史提交分数，你应当选择你的历史最高分作为成绩。