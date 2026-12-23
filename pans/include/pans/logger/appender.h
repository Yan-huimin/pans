#ifndef PANS_INCLUDE_PANS_LOGGER_APPENDER_H
#define PANS_INCLUDE_PANS_LOGGER_APPENDER_H

#include <memory>
#include <string>

#include <pans/export.h>
#include <pans/logger/log_level.h>

namespace pans {

namespace detail {
class AppenderAccess;
}

class PANS_API Appender final
{
public:
    class Impl;
    ~Appender() = default;
    Appender(const Appender&) = delete;
    Appender& operator=(const Appender&) = delete;
    Appender(Appender&&) = delete;
    Appender& operator=(Appender&&) = delete;

    void setLevel(LogLevel::Level level) noexcept;
    [[nodiscard]] LogLevel::Level getLevel() const noexcept;

    void flush();
    void sync();
private:
    explicit Appender(std::unique_ptr<Impl> impl) noexcept;
    std::unique_ptr<Impl> m_impl;

    // 友元函数：友元函数是非成员函数，但被授予访问某个类私有成员的权限。
    // 友元类：友元类是指整个类被授予访问另一个类私有成员的权限。友元类的所有成员函数都能访问。
    
    friend class detail::AppenderAccess; // 这表示：授予 AppenderAccess 访问 Appender 私有成员的权限。
};

using AppenderPtr = std::shared_ptr<Appender>;

[[nodiscard]] PANS_API AppenderPtr MakeStdoutAppender();
[[nodiscard]] PANS_API AppenderPtr MakeFileAppender(std::string file_name);


}

#endif