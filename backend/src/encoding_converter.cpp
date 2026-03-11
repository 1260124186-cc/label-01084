#include "encoding_converter.hpp"
#include "gb2312_unicode_table.hpp"
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <cstring>

namespace fs = std::filesystem;

namespace encoding {

// UTF-8 BOM字节序列
static const uint8_t UTF8_BOM[] = {0xEF, 0xBB, 0xBF};
static const size_t UTF8_BOM_SIZE = 3;

std::vector<std::string> EncodingConverter::getSupportedExtensions() {
    return {".h", ".cpp", ".hpp"};
}

bool EncodingConverter::hasUtf8Bom(const std::vector<uint8_t>& data) {
    if (data.size() < UTF8_BOM_SIZE) {
        return false;
    }
    return data[0] == UTF8_BOM[0] && 
           data[1] == UTF8_BOM[1] && 
           data[2] == UTF8_BOM[2];
}

bool EncodingConverter::isUtf8(const std::vector<uint8_t>& data) {
    size_t i = 0;
    // 跳过BOM
    if (hasUtf8Bom(data)) {
        i = UTF8_BOM_SIZE;
    }
    
    while (i < data.size()) {
        uint8_t byte = data[i];
        
        if (byte <= 0x7F) {
            // ASCII字符
            i++;
        } else if ((byte & 0xE0) == 0xC0) {
            // 2字节序列
            if (i + 1 >= data.size()) return false;
            if ((data[i + 1] & 0xC0) != 0x80) return false;
            i += 2;
        } else if ((byte & 0xF0) == 0xE0) {
            // 3字节序列
            if (i + 2 >= data.size()) return false;
            if ((data[i + 1] & 0xC0) != 0x80) return false;
            if ((data[i + 2] & 0xC0) != 0x80) return false;
            i += 3;
        } else if ((byte & 0xF8) == 0xF0) {
            // 4字节序列
            if (i + 3 >= data.size()) return false;
            if ((data[i + 1] & 0xC0) != 0x80) return false;
            if ((data[i + 2] & 0xC0) != 0x80) return false;
            if ((data[i + 3] & 0xC0) != 0x80) return false;
            i += 4;
        } else {
            // 无效的UTF-8起始字节
            return false;
        }
    }
    return true;
}

bool EncodingConverter::readFile(const std::string& path, std::vector<uint8_t>& data) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return false;
    }
    
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    data.resize(static_cast<size_t>(size));
    if (!file.read(reinterpret_cast<char*>(data.data()), size)) {
        return false;
    }
    
    return true;
}

bool EncodingConverter::writeFile(const std::string& path, const std::vector<uint8_t>& data) {
    std::ofstream file(path, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(data.data()), data.size());
    return file.good();
}

uint32_t EncodingConverter::gb2312CharToUnicode(uint8_t high, uint8_t low) {
    uint16_t gb2312Code = (static_cast<uint16_t>(high) << 8) | low;
    return GB2312UnicodeTable::getInstance().toUnicode(gb2312Code);
}

std::vector<uint8_t> EncodingConverter::unicodeToUtf8(uint32_t codepoint) {
    std::vector<uint8_t> result;
    
    if (codepoint <= 0x7F) {
        // 1字节 (ASCII)
        result.push_back(static_cast<uint8_t>(codepoint));
    } else if (codepoint <= 0x7FF) {
        // 2字节
        result.push_back(static_cast<uint8_t>(0xC0 | (codepoint >> 6)));
        result.push_back(static_cast<uint8_t>(0x80 | (codepoint & 0x3F)));
    } else if (codepoint <= 0xFFFF) {
        // 3字节
        result.push_back(static_cast<uint8_t>(0xE0 | (codepoint >> 12)));
        result.push_back(static_cast<uint8_t>(0x80 | ((codepoint >> 6) & 0x3F)));
        result.push_back(static_cast<uint8_t>(0x80 | (codepoint & 0x3F)));
    } else if (codepoint <= 0x10FFFF) {
        // 4字节
        result.push_back(static_cast<uint8_t>(0xF0 | (codepoint >> 18)));
        result.push_back(static_cast<uint8_t>(0x80 | ((codepoint >> 12) & 0x3F)));
        result.push_back(static_cast<uint8_t>(0x80 | ((codepoint >> 6) & 0x3F)));
        result.push_back(static_cast<uint8_t>(0x80 | (codepoint & 0x3F)));
    }
    
    return result;
}

std::vector<uint8_t> EncodingConverter::gb2312ToUtf8(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> result;
    result.reserve(data.size() * 3); // 预分配空间
    
    size_t i = 0;
    while (i < data.size()) {
        uint8_t byte = data[i];
        
        if (byte <= 0x7F) {
            // ASCII字符，直接复制
            result.push_back(byte);
            i++;
        } else if (byte >= 0xA1 && byte <= 0xF7 && i + 1 < data.size()) {
            // GB2312双字节字符
            uint8_t high = byte;
            uint8_t low = data[i + 1];
            
            if (low >= 0xA1 && low <= 0xFE) {
                uint32_t unicode = gb2312CharToUnicode(high, low);
                auto utf8Bytes = unicodeToUtf8(unicode);
                result.insert(result.end(), utf8Bytes.begin(), utf8Bytes.end());
                i += 2;
            } else {
                // 无效的低字节，使用替换字符
                auto utf8Bytes = unicodeToUtf8(0xFFFD);
                result.insert(result.end(), utf8Bytes.begin(), utf8Bytes.end());
                i++;
            }
        } else {
            // 无效字节，使用替换字符
            auto utf8Bytes = unicodeToUtf8(0xFFFD);
            result.insert(result.end(), utf8Bytes.begin(), utf8Bytes.end());
            i++;
        }
    }
    
    return result;
}

std::vector<uint8_t> EncodingConverter::addUtf8Bom(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> result;
    result.reserve(data.size() + UTF8_BOM_SIZE);
    
    // 如果已经有BOM，直接返回原数据
    if (hasUtf8Bom(data)) {
        return data;
    }
    
    // 添加BOM
    result.insert(result.end(), UTF8_BOM, UTF8_BOM + UTF8_BOM_SIZE);
    result.insert(result.end(), data.begin(), data.end());
    
    return result;
}

std::vector<uint8_t> EncodingConverter::removeUtf8Bom(const std::vector<uint8_t>& data) {
    if (hasUtf8Bom(data)) {
        return std::vector<uint8_t>(data.begin() + UTF8_BOM_SIZE, data.end());
    }
    return data;
}

bool EncodingConverter::isSupportedExtension(const std::string& path) {
    fs::path filePath(path);
    std::string ext = filePath.extension().string();
    
    // 转换为小写进行比较
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    
    auto extensions = getSupportedExtensions();
    return std::find(extensions.begin(), extensions.end(), ext) != extensions.end();
}

std::vector<std::string> EncodingConverter::getFilesInDirectory(const std::string& directory, bool recursive) {
    std::vector<std::string> files;
    
    try {
        if (recursive) {
            for (const auto& entry : fs::recursive_directory_iterator(directory)) {
                if (entry.is_regular_file() && isSupportedExtension(entry.path().string())) {
                    files.push_back(entry.path().string());
                }
            }
        } else {
            for (const auto& entry : fs::directory_iterator(directory)) {
                if (entry.is_regular_file() && isSupportedExtension(entry.path().string())) {
                    files.push_back(entry.path().string());
                }
            }
        }
    } catch (const std::exception& e) {
        // 忽略权限错误等
    }
    
    return files;
}

ConversionResult EncodingConverter::convertFile(const std::string& inputPath, 
                                                  const std::string& outputPath,
                                                  ConversionType type) {
    ConversionResult result;
    result.filePath = inputPath;
    result.success = false;
    
    // 读取文件
    std::vector<uint8_t> data;
    if (!readFile(inputPath, data)) {
        result.errorMessage = "无法读取文件";
        return result;
    }
    
    if (data.empty()) {
        result.errorMessage = "文件为空";
        return result;
    }
    
    std::vector<uint8_t> outputData;
    
    switch (type) {
        case ConversionType::GB2312_TO_UTF8_BOM: {
            // 检查是否已经是UTF-8，如果是则报错提示编码不匹配
            if (isUtf8(data)) {
                result.errorMessage = "文件已经是UTF-8编码，不是GB2312编码，无需转换";
                return result;
            }
            // GB2312转UTF-8，然后添加BOM
            auto utf8Data = gb2312ToUtf8(data);
            outputData = addUtf8Bom(utf8Data);
            break;
        }
        
        case ConversionType::GB2312_TO_UTF8_NO_BOM: {
            // 检查是否已经是UTF-8，如果是则报错提示编码不匹配
            if (isUtf8(data)) {
                result.errorMessage = "文件已经是UTF-8编码，不是GB2312编码，无需转换";
                return result;
            }
            // GB2312转UTF-8（不加BOM）
            outputData = gb2312ToUtf8(data);
            break;
        }
        
        case ConversionType::UTF8_BOM_TO_UTF8_NO_BOM: {
            if (!isUtf8(data)) {
                result.errorMessage = "文件不是有效的UTF-8编码";
                return result;
            }
            if (!hasUtf8Bom(data)) {
                result.errorMessage = "文件已经是UTF-8(无BOM)编码，无需转换";
                return result;
            }
            outputData = removeUtf8Bom(data);
            break;
        }
        
        case ConversionType::UTF8_NO_BOM_TO_UTF8_BOM: {
            if (!isUtf8(data)) {
                result.errorMessage = "文件不是有效的UTF-8编码";
                return result;
            }
            if (hasUtf8Bom(data)) {
                result.errorMessage = "文件已经是UTF-8(BOM)编码，无需转换";
                return result;
            }
            outputData = addUtf8Bom(data);
            break;
        }
    }
    
    // 确定输出路径
    std::string finalOutputPath = outputPath.empty() ? inputPath : outputPath;
    
    // 写入文件
    if (!writeFile(finalOutputPath, outputData)) {
        result.errorMessage = "无法写入文件";
        return result;
    }
    
    result.success = true;
    return result;
}

std::vector<ConversionResult> EncodingConverter::convertDirectory(const std::string& directory,
                                                                    ConversionType type,
                                                                    bool recursive) {
    std::vector<ConversionResult> results;
    
    auto files = getFilesInDirectory(directory, recursive);
    
    for (const auto& file : files) {
        auto result = convertFile(file, "", type);
        results.push_back(result);
    }
    
    return results;
}

} // namespace encoding
