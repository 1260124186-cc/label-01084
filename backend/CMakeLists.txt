cmake_minimum_required(VERSION 3.14)
project(encoding_converter VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译选项
if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# 头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 源文件
set(SOURCES
    src/encoding_converter.cpp
    src/gb2312_unicode_table.cpp
    src/main.cpp
)

# 可执行文件
add_executable(encoding_converter ${SOURCES})

# 安装规则
install(TARGETS encoding_converter
    RUNTIME DESTINATION bin
)

# 打印配置信息
message(STATUS "=== 编码转换工具配置信息 ===")
message(STATUS "C++ 标准: ${CMAKE_CXX_STANDARD}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "安装路径: ${CMAKE_INSTALL_PREFIX}")
