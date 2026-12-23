#ifndef PANS_SRC_LOGGER_FORMATTER_H
#define PANS_SRC_LOGGER_FORMATTER_H

#include <memory>
#include <string>
#include <vector>
#include <string_view>

#include "logger/buffer.h"
#include "logger/buffer_config.h"
#include "logger/log_record.h"

namespace pans::detail {

using FormattedRecordBuffer = InlineBuffer<FORMATTED_RECORD_INLINE_CAPACITY>;

class Formatter final
{

public:
    class FormatItem
    {
        public:
            virtual ~FormatItem() = default;
            virtual void format(const LogRecordView& record, FormattedRecordBuffer& output) const = 0;
    };

    // Formatter() = default;
    explicit Formatter(std::string_view pattern);

    void format(const LogRecordView& record, FormattedRecordBuffer& output) const;

    [[nodiscard]] const std::string& getPattern() const noexcept { return m_pattern; }

private:
    // 解析格式串
    int parse();

    // 添加items
    void addLiteral(std::string& literal);

private:
    std::string m_pattern = ""; // 保存原始格式串，例如 "[%p] %m%n"
    std::vector<std::unique_ptr<FormatItem>> m_items; // 保存解析后的格式项，按输出顺序排列
};


}


#endif