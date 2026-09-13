# thss-2025-compiler

This repository contains my personal solutions to the course assignments (PA). The original framework code is from [Nboxff/thss-2025-compiler](https://github.com/Nboxff/thss-2025-compiler).

## Project Structure

```
.
├── .devcontainer/          # VS Code Dev Container configuration (reuses docker/docker-compose.yml)
├── docker/                 # Docker development environment (Dockerfile + docker-compose.yml)
├── pa1/                    # PA1: ANTLR4-based lexical analyzer (SysY)
├── pa2/                    # PA2: Handwritten lexical analyzer (DragonLexer, C++)
├── pa3/                    # PA3: Code formatting (ANTLR4-based syntax analysis)
├── pa4/                    # PA4: Program interpreter (symbol table & semantic analysis, optional)
├── pa5/                    # PA5: Assembly exercises I (1.asm / 2.asm / 3.asm)
└── pa6/                    # PA6: Assembly exercises II (optional, only task 2 completed)
```

## PA Assignment Details

| PA | Content | Status |
|----|---------|--------|
| [PA1](./pa1/README.md) | Write a SysY lexical analyzer (g4 file) using ANTLR4, recognizing keywords, identifiers, integer constants, operators, and comments | ✅ |
| [PA2](./pa2/README.md) | Handwrite a C++ lexical analyzer (DragonLexer), implementing longest-match and rule priority | ✅ |
| [PA3](./pa3/README.md) | ANTLR4-based syntax analysis, implementing a SysY code formatting tool (SysYFormatter, Visitor pattern) | ✅ |
| [PA4](./pa4/README.md) | Program interpreter (symbol table & semantic analysis), supporting variables, integer arithmetic, print, and error checking (optional) | ✅ |
| [PA5](./pa5/README.md) | Assembly exercises I: add/subtract/multiply, variable byte sizes, array byte size (masm32) | ✅ |
| [PA6](./pa6/README.md) | Assembly exercises II: procedure parameters / string concatenation / low-8-bit bubble sort (optional) | ⚠️ Only task 2 completed (string concatenation) |

> PA4 and PA6 are optional assignments.

## Docker Development Environment

> **Note**: The Docker development environment (the `docker/` directory, `.devcontainer/`, and the instructions below) was set up by me personally to facilitate local development. It is **not** part of the original course framework code. Use it at your discretion.

The project includes a unified Docker development environment (based on Ubuntu 22.04, pre-installed with `build-essential`, `cmake`, `git`, `python3`, `openjdk-11`, `clangd`, etc.), which avoids the hassle of configuring the environment on your local machine.

### Starting with docker-compose

```bash
# Build the image and start the container
docker compose -f docker/docker-compose.yml up -d --build

# Enter the container
docker attach compiler-pa
```

After entering the container, the working directory is `/root/thss-2025-compiler`, which is synced in real time with the project root on the host machine. After modifying code locally, you can compile directly inside the container.

### Using the VS Code Dev Container

The `.devcontainer/devcontainer.json` in the project root reuses the `pa-env` service from `docker/docker-compose.yml` and automatically installs VS Code extensions such as C/C++ and CMake. After opening the project in VS Code, press `Cmd/Ctrl+Shift+P` and select **Dev Containers: Reopen in Container** to enter the container development environment.

### Common Commands

```bash
# Stop the container
docker compose -f docker/docker-compose.yml down

# Restart the container (dependencies are already installed; no need to rebuild)
docker compose -f docker/docker-compose.yml up -d
```

## License

[MIT](./LICENSE)

## Appendix

### 清华大学学生纪律处分管理规定实施细则

#### 第六章　学术不端、违反学习纪律的行为与处分

第二十一条 有下列违反课程学习纪律情形之一的，给予警告以上、留校察看以下处分：

（一）课程作业抄袭严重的；

（二）实验报告抄袭严重或者篡改实验数据的；

（三）期中、期末课程论文抄袭严重的；

（四）在课程学习过程中严重弄虚作假的其他情形。
