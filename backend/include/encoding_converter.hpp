#ifndef ENCODING_CONVERTER_HPP
#define ENCODING_CONVERTER_HPP

#include <string>
#include <vector>
#include <cstdint>

namespace encoding {

/**
 * 编码转换类型枚举
 */
enum class ConversionType {
    GB2312_TO_UTF8_BOM,      // GB2312 -> UTF-8 (BOM)
    GB2312_TO_UTF8_NO_BOM,   // GB2312 -> UTF-8 (No BOM)
    UTF8_BOM_TO_UTF8_NO_BOM, // UTF-8 (BOM) -> UTF-8 (No BOM)
    UTF8_NO_BOM_TO_UTF8_BOM  // UTF-8 (No BOM) -> UTF-8 (BOM)
};

/**
 * 转换结果结构
 */
struct ConversionResult {
    std::string filePath;
    bool success;
    std::string errorMessage;
};

/**
 * 编码转换器类
 */
class EncodingConverter {
public:
    EncodingConverter() = default;
    ~EncodingConverter() = default;

    /**
     * 转换单个文件
     * @param inputPath 输入文件路径
     * @param outputPath 输出文件路径（如果为空，则覆盖原文件）
     * @param type 转换类型
     * @return 转换结果
     */
    ConversionResult convertFile(const std::string& inputPath,
                                  const std::string& outputPath,
                                  ConversionType type);

    /**
     * 批量转换目录下的文件
     * @param directory 目录路径
     * @param type 转换类型
     * @param recursive 是否递归处理子目录
     * @return 转换结果列表
     */
    std::vector<ConversionResult> convertDirectory(const std::string& directory,
                                                    ConversionType type,
                                                    bool recursive = true);

    /**
     * 检测文件是否有UTF-8 BOM
     */
    static bool hasUtf8Bom(const std::vector<uint8_t>& data);

    /**
     * 检测文件是否为UTF-8编码
     */
    static bool isUtf8(const std::vector<uint8_t>& data);

    /**
     * 获取支持的文件扩展名列表
     */
    static std::vector<std::string> getSupportedExtensions();

private:
    /**
     * 读取文件内容到字节数组
     */
    bool readFile(const std::string& path, std::vector<uint8_t>& data);

    /**
     * 写入字节数组到文件
     */
    bool writeFile(const std::string& path, const std::vector<uint8_t>& data);

    /**
     * GB2312转UTF-8
     */
    std::vector<uint8_t> gb2312ToUtf8(const std::vector<uint8_t>& data);

    /**
     * 添加UTF-8 BOM
     */
    std::vector<uint8_t> addUtf8Bom(const std::vector<uint8_t>& data);

    /**
     * 移除UTF-8 BOM
     */
    std::vector<uint8_t> removeUtf8Bom(const std::vector<uint8_t>& data);

    /**
     * 检查文件扩展名是否支持
     */
    bool isSupportedExtension(const std::string& path);

    /**
     * 获取目录下所有文件
     */
    std::vector<std::string> getFilesInDirectory(const std::string& directory, bool recursive);

    /**
     * GB2312单字符转Unicode码点
     */
    uint32_t gb2312CharToUnicode(uint8_t high, uint8_t low);

    /**
     * Unicode码点转UTF-8字节序列
     */
    std::vector<uint8_t> unicodeToUtf8(uint32_t codepoint);

    /**
     * Unicode码点转UTF-8字节序列，直接写入目标vector
     */
    void unicodeToUtf8(uint32_t codepoint, std::vector<uint8_t>& output);
};

} // namespace encoding

#endif // ENCODING_CONVERTER_HPP
