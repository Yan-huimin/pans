#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <memory>
#include <mutex>
#include <sstream>
#include <string_view>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMIMAX
#define NOMIMAX
#endif
#include <windows.h>
#include <dbghelp.h>
#else
#include <cxxabi.h>
#include <elfutils/libdwelf.h>
#include <execinfo.h>
#include <unistd.h>
#endif


#include <pans/utils/system_utils.h>

namespace pans {


std::chrono::steady_clock::duration GetElapsedTime() noexcept
{
    static const auto START_TIME = std::chrono::steady_clock::now();
    return std::chrono::steady_clock::now() - START_TIME;
}

// 获取协程ID
u64 GetFiberID() noexcept
{
    return 0;
}

namespace {

#if defined(_WIN32)


std::mutex& GetDbgMutex()
{
    static std::mutex mutex;
    return mutex;
}

class DbgHelpContext final
{
public:
    DbgHelpContext()
        : m_process(GetCurrentProcess())
    {
        SymSetOptions(SymGetOptions() | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
        m_initialized = SymInitialize(m_process, nullptr, TRUE) == TRUE;
    }

    ~DbgHelpContext()
    {
        if(m_initialized)
        {
            SymCleanup(m_process);
        }
    }

    DbgHelpContext(const DbgHelpContext&) = delete;
    DbgHelpContext& operator=(const DbgHelpContext&) = delete;

    [[nodiscard]] HANDLE process() const noexcept
    {
        return m_process;
    }

    [[nodiscard]] bool initialized() const noexcept
    {
        return m_initialized;
    }
private:
    HANDLE m_process;
    bool m_initialized{false};
};

#endif


}


}