#pragma once
#include <string_view>
#include <fmt/core.h>

namespace sml_demo::Log {

enum class Level { Trace, Debug, Info, Warn, Error, Critical };

struct SourceLoc {
    const char* filename;
    int line;
    const char* funcname;
};


namespace detail {
    static constexpr const char* FileNameOnly(const char* path) {
        const char* last_slash = path;
        for (const char* p = path; p && *p; ++p) {
            if (*p == '/') {
                last_slash = p + 1;
            }
        }
        return last_slash;
    }
}

void LogInternal(SourceLoc loc, Level lvl, std::string_view message);

template <typename... Args>
void Info(SourceLoc loc, fmt::format_string<Args...> fmt, Args&&... args) {
    LogInternal(loc, Level::Info, fmt::vformat(fmt, fmt::make_format_args(args...)));
}

template <typename... Args>
void Error(SourceLoc loc, fmt::format_string<Args...> fmt, Args&&... args) {
    LogInternal(loc, Level::Error, fmt::vformat(fmt, fmt::make_format_args(args...)));
}

void Initialize();

} // namespace sml_demo::Log


#define LOG_INFO(fmt_str, ...) \
    sml_demo::Log::Info({sml_demo::Log::detail::FileNameOnly(__FILE__), __LINE__, __func__}, fmt_str, ##__VA_ARGS__)
#define LOG_ERROR(fmt_str, ...) \
    sml_demo::Log::Error({sml_demo::Log::detail::FileNameOnly(__FILE__), __LINE__, __func__}, fmt_str, ##__VA_ARGS__)
