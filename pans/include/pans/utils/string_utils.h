#ifndef PANS_INCLUDE_PANS_UTILS_STRING_UTILS_H
#define PANS_INCLUDE_PANS_UTILS_STRING_UTILS_H

#include <cstring>
#include <cstdarg>
#include <string_view>

#include <pans/export.h>

namespace pans {

class PANS_API StringUtils final
{
public:
    StringUtils() = delete;
    // w-char 在windows上是utf-16 在linux上是utf-32
    // 这个函数就是把这个w-char转到utf-8
    [[nodiscard]] static std::string WStringToString(std::wstring_view text) noexcept;
    // 这个函数就是将utf-8转到对应的平台的w-char类型
    [[nodiscard]] static std::wstring StringToWString(std::string_view text) noexcept;
};

}

#endif