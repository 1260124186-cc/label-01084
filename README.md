# 文件编码转换工具

## How to Run

```bash
# 1. 构建服务
docker-compose build

# 2. 查看帮助信息
docker-compose run --rm backend --help

# 3. 转换文件示例（将文件放入 backend/data 目录，会挂载到容器的 /data）
# GB2312 转 UTF-8 (BOM) — 批量转换 gb2312_* 文件
docker-compose run --rm backend 1 /data/gb2312_sample.cpp

# GB2312 转 UTF-8 (无BOM)
docker-compose run --rm backend 2 /data/gb2312_header.h

# UTF-8 (BOM) 转 UTF-8 (无BOM)
docker-compose run --rm backend 3 /data/utf8bom_sample.cpp

# UTF-8 (无BOM) 转 UTF-8 (BOM)
docker-compose run --rm backend 4 /data/utf8nobom_header.h

# 4. 验证转换结果
file backend/data/*.cpp backend/data/*.hpp backend/data/*.h
```

## Services

| 服务名 | 描述 | 端口 |
|--------|------|------|
| backend | 文件编码转换工具（命令行工具） | 无（命令行工具） |

## 测试账号

本项目为命令行工具，无需账号登录。

## 题目内容

给我写一个文件编码转换项目，采用纯C++实现：
1. 从gb2312(936)到utf-8(bom)
2. 从gb2312(936)到utf-8(No bom)
3. 从utf-8(bom)到utf-8（no bom）
4. 从utf-8(no bom)到utf-8(bom)

支持批量转换，固定识别*.h *.cpp *.hpp几种文件类型

---

## 项目介绍

xu y。

### 功能特性

- **GB2312 → UTF-8 (BOM)**: 将GB2312编码文件转换为带BOM的UTF-8
- **GB2312 → UTF-8 (无BOM)**: 将GB2312编码文件转换为不带BOM的UTF-8
- **UTF-8 (BOM) → UTF-8 (无BOM)**: 移除UTF-8文件的BOM标记
- **UTF-8 (无BOM) → UTF-8 (BOM)**: 为UTF-8文件添加BOM标记
- **批量转换**: 支持目录递归扫描
- **文件类型过滤**: 自动识别 `*.h`、`*.cpp`、`*.hpp` 文件

### 项目结构

```
.
├── docker-compose.yml          # Docker Compose 配置
├── .gitignore                  # Git 忽略文件
├── README.md                   # 项目说明
└── backend/                    # 后端项目
    ├── Dockerfile              # Docker 构建文件
    ├── CMakeLists.txt          # CMake 构建配置
    ├── Makefile                # Make 构建配置
    ├── data/                   # 测试数据目录（挂载到容器 /data）
    │   ├── gb2312_sample.cpp       # GB2312 编码 - C++ 源文件
    │   ├── gb2312_header.h         # GB2312 编码 - 头文件
    │   ├── gb2312_utils.hpp        # GB2312 编码 - 工具头文件
    │   ├── utf8bom_sample.cpp      # UTF-8 BOM 编码 - C++ 源文件
    │   ├── utf8bom_header.h        # UTF-8 BOM 编码 - 头文件
    │   ├── utf8bom_utils.hpp       # UTF-8 BOM 编码 - 工具头文件
    │   ├── utf8nobom_sample.cpp    # UTF-8 无BOM 编码 - C++ 源文件
    │   ├── utf8nobom_header.h      # UTF-8 无BOM 编码 - 头文件
    │   └── utf8nobom_utils.hpp     # UTF-8 无BOM 编码 - 工具头文件
    ├── include/
    │   ├── encoding_converter.hpp    # 编码转换器头文件
    │   └── gb2312_unicode_table.hpp  # GB2312-Unicode映射表头文件
    └── src/
        ├── encoding_converter.cpp    # 编码转换器实现
        ├── gb2312_unicode_table.cpp  # GB2312-Unicode映射表实现
        └── main.cpp                  # 主程序入口
```

### 命令行参数

```
用法: encoding_converter <转换类型> <路径> [选项]

转换类型:
  1, --gb2312-to-utf8-bom       GB2312 -> UTF-8 (BOM)
  2, --gb2312-to-utf8           GB2312 -> UTF-8 (无BOM)
  3, --utf8-bom-to-utf8         UTF-8 (BOM) -> UTF-8 (无BOM)
  4, --utf8-to-utf8-bom         UTF-8 (无BOM) -> UTF-8 (BOM)

选项:
  -r, --recursive               递归处理子目录（默认启用）
  -n, --no-recursive            不递归处理子目录
  -o, --output <路径>           指定输出路径（仅单文件模式）
  -h, --help                    显示帮助信息

支持的文件类型: *.h, *.cpp, *.hpp
```

### 使用示例

```bash
# 将 gb2312 文件从 GB2312 转换为 UTF-8(BOM)
docker-compose run --rm backend 1 /data/gb2312_sample.cpp

# 将单个文件从 GB2312 转换为 UTF-8(无BOM)
docker-compose run --rm backend --gb2312-to-utf8 /data/gb2312_header.h

# 非递归方式移除 UTF-8 BOM
docker-compose run --rm backend 3 /data -n
```

### 自测流程

项目已在 `backend/data/` 目录下提供测试文件，按以下步骤进行自测：

#### 1. 构建项目

```bash
docker-compose build
```

#### 2. 验证构建成功

```bash
docker-compose run --rm backend --help
```

#### 3. 执行编码转换测试

```bash
# 测试1: GB2312 转 UTF-8 (BOM)
docker-compose run --rm backend 1 /data/gb2312_sample.cpp

# 测试2: GB2312 转 UTF-8 (无BOM)
docker-compose run --rm backend 2 /data/gb2312_header.h

# 测试3: UTF-8 BOM 转 无BOM
docker-compose run --rm backend 3 /data/utf8bom_utils.hpp

# 测试4: UTF-8 无BOM 转 BOM
docker-compose run --rm backend 4 /data/utf8nobom_sample.cpp
```

#### 4. 验证转换结果

```bash
# 方法一：使用 file 命令检测编码
file backend/data/*.cpp backend/data/*.hpp backend/data/*.h

# 方法二：查看文件头部十六进制（BOM 标志为 EF BB BF）
xxd backend/data/gb2312_sample.cpp | head -1

# 方法三：直接查看文件内容确认中文显示正常
cat backend/data/utf8bom_sample.cpp
```

#### 5. 结果判断标准

| 编码类型 | file 命令输出 |
|----------|---------------|
| UTF-8 (BOM) | `UTF-8 Unicode (with BOM) text` |
| UTF-8 (无BOM) | `UTF-8 Unicode text` |
| GB2312 | `ISO-8859 text` 或 `Non-ISO extended-ASCII text` |

### 技术说明

#### 编码检测

- 自动检测UTF-8 BOM（0xEF 0xBB 0xBF）
- 使用UTF-8序列验证算法检测是否为有效UTF-8
- 非UTF-8文件默认作为GB2312处理

#### GB2312编码

GB2312是一种双字节编码：
- 高字节范围：0xA1 - 0xF7
- 低字节范围：0xA1 - 0xFE
- 包含6763个汉字和682个符号

#### Docker 多架构支持

本项目 Docker 镜像支持以下架构：
- linux/amd64 (Intel/AMD x86_64)
- linux/arm64 (Apple Silicon M1/M2/M3, ARM服务器)

验证 ARM 支持：
```bash
docker pull --platform linux/arm64 gcc:13
docker pull --platform linux/arm64 debian:bookworm-slim
```

### 依赖

- C++17 标准库
- GCC 13+ 或 Clang 15+
- Docker & Docker Compose

### 许可证

MIT License
