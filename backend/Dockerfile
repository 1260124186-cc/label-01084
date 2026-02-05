# 文件编码转换工具 Dockerfile
# 支持 ARM64 和 AMD64 架构

# 使用 Debian bookworm 作为构建和运行的统一基础镜像
FROM debian:bookworm-slim AS builder

# 安装编译工具
RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ \
    make \
    && rm -rf /var/lib/apt/lists/*

# 设置工作目录
WORKDIR /app

# 复制源代码
COPY CMakeLists.txt Makefile ./
COPY include/ ./include/
COPY src/ ./src/

# 编译项目（使用静态链接 libstdc++）
RUN make clean 2>/dev/null || true && \
    g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude \
    -c src/encoding_converter.cpp -o src/encoding_converter.o && \
    g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude \
    -c src/gb2312_unicode_table.cpp -o src/gb2312_unicode_table.o && \
    g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude \
    -c src/main.cpp -o src/main.o && \
    g++ -std=c++17 -O2 -static-libstdc++ -static-libgcc \
    -o encoding_converter src/encoding_converter.o src/gb2312_unicode_table.o src/main.o

# 使用相同的运行时镜像
FROM debian:bookworm-slim

# 创建工作目录
WORKDIR /app

# 从构建阶段复制编译好的二进制文件
COPY --from=builder /app/encoding_converter /usr/local/bin/

# 创建数据目录
RUN mkdir -p /data

# 设置工作目录为数据目录
WORKDIR /data

# 设置入口点
ENTRYPOINT ["encoding_converter"]

# 默认显示帮助信息
CMD ["--help"]
