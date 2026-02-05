/**
 * @file test_header.h
 * @brief 测试头文件 - 编码转换测试
 * @author 测试作者
 */

#ifndef TEST_HEADER_H
#define TEST_HEADER_H

#include <string>
#include <vector>

// 常量定义
const std::string APP_NAME = "编码转换工具";
const std::string VERSION = "1.0.0";

/**
 * @brief 文件信息结构体
 * 用于存储文件的基本信息
 */
struct FileInfo {
    std::string 文件名;      // 文件名称
    std::string 文件路径;    // 文件完整路径
    size_t 文件大小;         // 文件大小（字节）
    std::string 编码类型;    // 文件编码类型
};

/**
 * @brief 编码转换器接口
 * 定义编码转换的基本操作
 */
class IEncoder {
public:
    virtual ~IEncoder() = default;

    // 转换文件编码
    virtual bool convert(const std::string& 输入路径, const std::string& 输出路径) = 0;

    // 检测文件编码
    virtual std::string detect(const std::string& 文件路径) = 0;
};

#endif // TEST_HEADER_H
