#ifndef GB2312_UNICODE_TABLE_HPP
#define GB2312_UNICODE_TABLE_HPP

#include <cstdint>
#include <unordered_map>

namespace encoding {

/**
 * GB2312到Unicode的映射表
 * GB2312编码范围: 高字节 0xA1-0xF7, 低字节 0xA1-0xFE
 * 这里存储的是 (高字节 << 8 | 低字节) -> Unicode码点
 */
class GB2312UnicodeTable {
public:
    static GB2312UnicodeTable& getInstance() {
        static GB2312UnicodeTable instance;
        return instance;
    }

    /**
     * 根据GB2312编码获取Unicode码点
     * @param gb2312Code GB2312编码 (高字节 << 8 | 低字节)
     * @return Unicode码点，如果找不到返回0xFFFD (替换字符)
     */
    uint32_t toUnicode(uint16_t gb2312Code) const {
        auto it = table_.find(gb2312Code);
        if (it != table_.end()) {
            return it->second;
        }
        return 0xFFFD; // Unicode替换字符
    }

private:
    GB2312UnicodeTable() {
        initTable();
    }
    
    void initTable();
    
    std::unordered_map<uint16_t, uint32_t> table_;
};

} // namespace encoding

#endif // GB2312_UNICODE_TABLE_HPP
