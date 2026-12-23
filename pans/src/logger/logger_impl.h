#ifndef PANS_SRC_LOGGER_LOGGER_IMPL_H
#define PANS_SRC_LOGGER_LOGGER_IMPL_H

#include <atomic>
#include <shared_mutex>
#include <string>
#include <vector>

#include <pans/logger/logger.h>

#include "logger/formatter.h"
#include "logger/log_record.h"
#include "pans/logger/appender.h"
#include "pans/logger/log_level.h"

namespace pans{

class Logger::Impl
{
public:
    explicit Impl(std::string name);
    [[nodiscard]] bool shouldLog(LogLevel::Level level) const noexcept;
    void submit(const detail::LogRecordView& record) noexcept;
    void setLevel(LogLevel::Level level) noexcept;
    [[nodiscard]] LogLevel::Level getLevel() const noexcept;
    [[nodiscard]] std::string_view getName() const noexcept;
    void setFormatter(std::shared_ptr<const detail::Formatter> formatter);
    [[nodiscard]] std::shared_ptr<const detail::Formatter> getFormatter() const noexcept;
    void addAppender(AppenderPtr appender);
    void removeAppender(const AppenderPtr& appender);
    void clearAppenders();

    void flush();
    void sync();
    void setRoot(LoggerPtr root) noexcept;

private:
    std::string m_name; // 标识日志来源 比如'network' 'database'
    std::atomic<LogLevel::Level> m_level{LogLevel::Level::LOG_LV_DEBUG}; // 设置最低处理级别 info以下忽略

    mutable std::shared_mutex m_mutex; // 保护共享配置，多线程下读取和修改输出器列表
    std::shared_ptr<const detail::Formatter> m_formatter; // 决定日志的文本格式
    std::vector<AppenderPtr> m_appenders;   // 决定输出目的地（控制台、文件...）
    LoggerPtr m_root;   // 后备日志器
};


namespace detail{

class LoggerAccess final
{
public:
    static void Submit(Logger& logger, const LogRecordView& record) noexcept;
    static void SetRoot(Logger& logger, LoggerPtr root) noexcept;
};



};


}


#endif