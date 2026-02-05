# 文件编码转换工具 Dockerfile
# 支持 ARM64 和 AMD64 架构

# 使用官方 GCC 镜像作为基础（支持多架构）
FROM gcc:13 AS builder

# 设置工作目录
WORKDIR /app

# 复制源代码
COPY CMakeLists.txt Makefile ./
COPY include/ ./include/
COPY src/ ./src/

# 编译项目
RUN make clean 2>/dev/null || true && make

# 使用精简的运行时镜像
FROM debian:bookworm-slim

# 安装运行时依赖
RUN apt-get update && apt-get install -y --no-install-recommends \
    libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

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
