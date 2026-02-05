#include "encoding_converter.hpp"
#include <iostream>
#include <string>
#include <cstring>
#include <filesystem>

namespace fs = std::filesystem;

/**
 * 显示帮助信息
 */
void showHelp(const char* programName) {
    std::cout << "文件编码转换工具 - 纯C++实现\n";
    std::cout << "==============================\n\n";
    std::cout << "用法: " << programName << " <转换类型> <路径> [选项]\n\n";
    std::cout << "转换类型:\n";
    std::cout << "  1, --gb2312-to-utf8-bom       GB2312 -> UTF-8 (BOM)\n";
    std::cout << "  2, --gb2312-to-utf8           GB2312 -> UTF-8 (无BOM)\n";
    std::cout << "  3, --utf8-bom-to-utf8         UTF-8 (BOM) -> UTF-8 (无BOM)\n";
    std::cout << "  4, --utf8-to-utf8-bom         UTF-8 (无BOM) -> UTF-8 (BOM)\n\n";
    std::cout << "路径:\n";
    std::cout << "  可以是单个文件或目录\n\n";
    std::cout << "选项:\n";
    std::cout << "  -r, --recursive               递归处理子目录（默认启用）\n";
    std::cout << "  -n, --no-recursive            不递归处理子目录\n";
    std::cout << "  -o, --output <路径>           指定输出路径（仅单文件模式）\n";
    std::cout << "  -h, --help                    显示此帮助信息\n\n";
    std::cout << "支持的文件类型: *.h, *.cpp, *.hpp\n\n";
    std::cout << "示例:\n";
    std::cout << "  " << programName << " 1 ./src                    # 将src目录下的文件从GB2312转换为UTF-8(BOM)\n";
    std::cout << "  " << programName << " --gb2312-to-utf8 main.cpp  # 将单个文件从GB2312转换为UTF-8(无BOM)\n";
    std::cout << "  " << programName << " 3 ./project -n             # 非递归方式移除UTF-8 BOM\n";
}

/**
 * 获取转换类型描述
 */
std::string getConversionTypeDescription(encoding::ConversionType type) {
    switch (type) {
        case encoding::ConversionType::GB2312_TO_UTF8_BOM:
            return "GB2312 -> UTF-8 (BOM)";
        case encoding::ConversionType::GB2312_TO_UTF8_NO_BOM:
            return "GB2312 -> UTF-8 (无BOM)";
        case encoding::ConversionType::UTF8_BOM_TO_UTF8_NO_BOM:
            return "UTF-8 (BOM) -> UTF-8 (无BOM)";
        case encoding::ConversionType::UTF8_NO_BOM_TO_UTF8_BOM:
            return "UTF-8 (无BOM) -> UTF-8 (BOM)";
        default:
            return "未知转换类型";
    }
}

/**
 * 解析转换类型
 */
bool parseConversionType(const std::string& arg, encoding::ConversionType& type) {
    if (arg == "1" || arg == "--gb2312-to-utf8-bom") {
        type = encoding::ConversionType::GB2312_TO_UTF8_BOM;
        return true;
    } else if (arg == "2" || arg == "--gb2312-to-utf8") {
        type = encoding::ConversionType::GB2312_TO_UTF8_NO_BOM;
        return true;
    } else if (arg == "3" || arg == "--utf8-bom-to-utf8") {
        type = encoding::ConversionType::UTF8_BOM_TO_UTF8_NO_BOM;
        return true;
    } else if (arg == "4" || arg == "--utf8-to-utf8-bom") {
        type = encoding::ConversionType::UTF8_NO_BOM_TO_UTF8_BOM;
        return true;
    }
    return false;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        showHelp(argv[0]);
        return 1;
    }
    
    // 检查帮助选项
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
            showHelp(argv[0]);
            return 0;
        }
    }
    
    if (argc < 3) {
        std::cerr << "错误: 参数不足\n\n";
        showHelp(argv[0]);
        return 1;
    }
    
    // 解析转换类型
    encoding::ConversionType conversionType;
    if (!parseConversionType(argv[1], conversionType)) {
        std::cerr << "错误: 无效的转换类型 '" << argv[1] << "'\n\n";
        showHelp(argv[0]);
        return 1;
    }
    
    // 解析路径
    std::string path = argv[2];
    
    // 解析选项
    bool recursive = true;
    std::string outputPath;
    
    for (int i = 3; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-r" || arg == "--recursive") {
            recursive = true;
        } else if (arg == "-n" || arg == "--no-recursive") {
            recursive = false;
        } else if ((arg == "-o" || arg == "--output") && i + 1 < argc) {
            outputPath = argv[++i];
        } else {
            std::cerr << "警告: 未知选项 '" << arg << "'\n";
        }
    }
    
    encoding::EncodingConverter converter;
    
    std::cout << "编码转换工具\n";
    std::cout << "============\n";
    std::cout << "转换类型: " << getConversionTypeDescription(conversionType) << "\n";
    std::cout << "输入路径: " << path << "\n";
    std::cout << "递归模式: " << (recursive ? "是" : "否") << "\n";
    std::cout << "\n";
    
    // 检查路径是文件还是目录
    fs::path fsPath(path);
    
    if (!fs::exists(fsPath)) {
        std::cerr << "错误: 路径不存在 '" << path << "'\n";
        return 1;
    }
    
    if (fs::is_regular_file(fsPath)) {
        // 单文件模式
        std::cout << "处理文件: " << path << "\n";
        
        auto result = converter.convertFile(path, outputPath, conversionType);
        
        if (result.success) {
            std::cout << "  [成功] " << result.filePath << "\n";
        } else {
            std::cout << "  [失败] " << result.filePath << ": " << result.errorMessage << "\n";
        }
        
        return result.success ? 0 : 1;
    } else if (fs::is_directory(fsPath)) {
        // 目录模式
        std::cout << "处理目录: " << path << "\n";
        std::cout << "支持的扩展名: ";
        auto exts = encoding::EncodingConverter::getSupportedExtensions();
        for (size_t i = 0; i < exts.size(); ++i) {
            std::cout << "*" << exts[i];
            if (i < exts.size() - 1) std::cout << ", ";
        }
        std::cout << "\n\n";
        
        auto results = converter.convertDirectory(path, conversionType, recursive);
        
        int successCount = 0;
        int failCount = 0;
        
        for (const auto& result : results) {
            if (result.success) {
                std::cout << "[成功] " << result.filePath << "\n";
                successCount++;
            } else {
                std::cout << "[失败] " << result.filePath << ": " << result.errorMessage << "\n";
                failCount++;
            }
        }
        
        std::cout << "\n";
        std::cout << "处理完成\n";
        std::cout << "========\n";
        std::cout << "总文件数: " << results.size() << "\n";
        std::cout << "成功: " << successCount << "\n";
        std::cout << "失败: " << failCount << "\n";
        
        return failCount > 0 ? 1 : 0;
    } else {
        std::cerr << "错误: 路径不是有效的文件或目录\n";
        return 1;
    }
}
