/**
 * @file test_utils.hpp
 * @brief 工具函数头文件
 * @description 包含各种实用工具函数
 */

#pragma once

#include <string>
#include <fstream>
#include <iostream>

namespace utils {

/**
 * @brief 读取文件内容
 * @param 文件路径 要读取的文件路径
 * @return 文件内容字符串
 */
inline std::string readFile(const std::string& 文件路径) {
    std::ifstream file(文件路径, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "无法打开文件: " << 文件路径 << std::endl;
        return "";
    }

    std::string content;
    file.seekg(0, std::ios::end);
    content.resize(file.tellg());
    file.seekg(0, std::ios::beg);
    file.read(&content[0], content.size());

    return content;
}

/**
 * @brief 写入文件内容
 * @param 文件路径 要写入的文件路径
 * @param 内容 要写入的内容
 * @return 是否成功
 */
inline bool writeFile(const std::string& 文件路径, const std::string& 内容) {
    std::ofstream file(文件路径, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "无法创建文件: " << 文件路径 << std::endl;
        return false;
    }

    file.write(内容.c_str(), 内容.size());
    return true;
}

/**
 * @brief 打印分隔线
 * @param 字符 分隔线使用的字符
 * @param 长度 分隔线长度
 */
inline void printSeparator(char 字符 = '-', int 长度 = 50) {
    for (int i = 0; i < 长度; ++i) {
        std::cout << 字符;
    }
    std::cout << std::endl;
}

// 中文常量
const std::string 成功消息 = "操作成功完成！";
const std::string 失败消息 = "操作失败，请检查输入。";
const std::string 警告消息 = "警告：请注意以下问题。";

} // namespace utils
