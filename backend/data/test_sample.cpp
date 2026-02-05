// 测试文件 - 编码转换测试
// Test file - Encoding conversion test

#include <iostream>
#include <string>

/**
 * 这是一个测试类
 * 用于验证编码转换功能
 */
class TestClass {
public:
    // 构造函数
    TestClass() {
        std::cout << "创建测试对象" << std::endl;
    }

    // 析构函数
    ~TestClass() {
        std::cout << "销毁测试对象" << std::endl;
    }

    // 打印中文消息
    void printMessage() {
        std::cout << "你好，世界！" << std::endl;
        std::cout << "这是一个编码转换测试程序。" << std::endl;
    }
};

int main() {
    // 主函数入口
    TestClass test;
    test.printMessage();

    // 测试中文字符串
    std::string msg = "编码转换成功！";
    std::cout << msg << std::endl;

    return 0;
}
