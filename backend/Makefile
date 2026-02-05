# 编码转换工具 Makefile
# 用于不使用CMake的简单构建

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2
INCLUDES = -Iinclude

# 源文件
SOURCES = src/encoding_converter.cpp src/gb2312_unicode_table.cpp src/main.cpp

# 目标
TARGET = encoding_converter

# 对象文件
OBJECTS = $(SOURCES:.cpp=.o)

# 默认目标
all: $(TARGET)

# 链接
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# 编译规则
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# 清理
clean:
	rm -f $(TARGET) src/*.o

# 安装
install: $(TARGET)
	install -m 755 $(TARGET) /usr/local/bin/

# 卸载
uninstall:
	rm -f /usr/local/bin/$(TARGET)

# 测试
test: $(TARGET)
	@echo "运行测试..."
	./$(TARGET) --help

.PHONY: all clean install uninstall test
