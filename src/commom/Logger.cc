#include "Logger.h"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <memory>
#include <mutex>
#include <vector>

namespace sml_demo::Log {

static std::shared_ptr<spdlog::logger> g_logger;
static std::once_flag g_init_once;

static_assert(static_cast<int>(Level::Trace)    == static_cast<int>(spdlog::level::trace),    "Level mapping mismatch: Trace");
static_assert(static_cast<int>(Level::Debug)    == static_cast<int>(spdlog::level::debug),    "Level mapping mismatch: Debug");
static_assert(static_cast<int>(Level::Info)     == static_cast<int>(spdlog::level::info),     "Level mapping mismatch: Info");
static_assert(static_cast<int>(Level::Warn)     == static_cast<int>(spdlog::level::warn),     "Level mapping mismatch: Warn");
static_assert(static_cast<int>(Level::Error)    == static_cast<int>(spdlog::level::err),      "Level mapping mismatch: Error");
static_assert(static_cast<int>(Level::Critical) == static_cast<int>(spdlog::level::critical), "Level mapping mismatch: Critical");

void Initialize() {
    std::call_once(g_init_once, []() {
        // 创建彩色控制台日志器
        g_logger = spdlog::stdout_color_mt("console");

        fmt::print("Logging initialized\n");

        // 设置符合 Linux 开发习惯的格式
        // [%s:%#] -> [文件名:行号]
        // %! -> 函数名
        g_logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] [%s:%# %!] %v");

        spdlog::set_default_logger(g_logger);
    });
}

void LogInternal(SourceLoc loc, Level lvl, std::string_view message) {
    if (!g_logger) {
        Initialize();
    }
    spdlog::source_loc spd_loc{loc.filename, loc.line, loc.funcname};
    g_logger->log(spd_loc, static_cast<spdlog::level::level_enum>(lvl), message);
}
}
