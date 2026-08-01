# thss-2025-compiler

PA and Lab framework for Assembly and Compilation Principles 2025 Fall course of THSS.

本仓库为课程作业（PA）的个人解答，原始框架代码来自 [Nboxff/thss-2025-compiler](https://github.com/Nboxff/thss-2025-compiler)。

## 项目结构

```
.
├── .devcontainer/          # VS Code Dev Container 配置（复用 docker/docker-compose.yml）
├── docker/                 # Docker 开发环境（Dockerfile + docker-compose.yml）
├── pa1/                    # PA1: 基于 ANTLR4 的词法分析器（SysY）
├── pa2/                    # PA2: 手写词法分析器（DragonLexer，C++）
├── pa3/                    # PA3: 代码格式化（基于 ANTLR4 的语法分析）
├── pa4/                    # PA4: 程序解释器（符号表与语义分析，选做）
├── pa5/                    # PA5: 汇编练习 I（1.asm / 2.asm / 3.asm）
└── pa6/                    # PA6: 汇编练习 II（选做，仅完成第 2 题）
```

## PA 作业内容

| PA | 内容 | 完成情况 |
|----|------|----------|
| [PA1](./pa1/PA1.md) | 基于 ANTLR4 编写 SysY 语言的词法分析器（g4 文件），识别关键字、标识符、整数常量、运算符及注释 | ✅ |
| [PA2](./pa2/PA2.md) | 手写 C++ 词法分析器（DragonLexer），实现最长匹配与规则优先级 | ✅ |
| [PA3](./pa3/PA3.md) | 基于 ANTLR4 的语法分析，实现 SysY 代码格式化工具（SysYFormatter，Visitor 模式） | ✅ |
| [PA4](./pa4/PA4.md) | 程序解释器（符号表与语义分析），支持变量、整数运算、print 及错误检查（选做） | ✅ |
| [PA5](./pa5/PA5.md) | 汇编练习 I：加减乘运算、变量字节数、数组字节数（masm32） | ✅ |
| [PA6](./pa6/PA6.md) | 汇编练习 II：显示过程参数 / 字符串连接 / 低 8 位冒泡排序（选做） | ⚠️ 仅完成第 2 题（字符串连接） |

> PA4、PA6 为选做作业。

## Docker 开发环境

项目配备了统一的 Docker 开发环境（基于 Ubuntu 22.04，预装 `build-essential`、`cmake`、`git`、`python3`、`openjdk-11`、`clangd` 等），可免去本机环境配置的麻烦。

### 使用 docker-compose 启动

```bash
# 构建镜像并启动容器
docker compose -f docker/docker-compose.yml up -d --build

# 进入容器
docker attach compiler-pa
```

进入容器后工作目录为 `/root/thss-2025-compiler`，该目录与宿主机项目根目录实时同步，本地修改代码后容器内即可直接编译。

### 使用 VS Code Dev Container

项目根目录下的 `.devcontainer/devcontainer.json` 复用了 `docker/docker-compose.yml` 中的 `pa-env` 服务，并自动安装 C/C++、CMake 等 VS Code 扩展。在 VS Code 中打开项目后，按 `Cmd/Ctrl+Shift+P` 选择 **Dev Containers: Reopen in Container** 即可进入容器开发环境。

### 常用命令

```bash
# 停止容器
docker compose -f docker/docker-compose.yml down

# 重启容器（依赖已安装，无需重新构建）
docker compose -f docker/docker-compose.yml up -d
```

## License

[MIT](./LICENSE)