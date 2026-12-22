#pragma once
#ifndef BONSAI_LOGGER_INL
#define BONSAI_LOGGER_INL

#include <spdlog/spdlog.h>
#include "Logger.hpp"

namespace Bonsai
{
    template<typename... Args>
    inline void Logger::Log(LogLevel const& level, format_string_t<Args...> const& fmt, Args&&... args)
    {
        spdlog::level::level_enum const logLevel = static_cast<spdlog::level::level_enum>(level);
        spdlog::default_logger_raw()->log(logLevel, fmt, std::forward<Args>(args)...);
    }
    
    template<typename... Args>
    inline void Logger::Log(SourceLocation const& location, LogLevel const& level, format_string_t<Args...> const& fmt, Args&&... args)
    {
        spdlog::level::level_enum const logLevel = static_cast<spdlog::level::level_enum>(level);
        spdlog::default_logger_raw()->log(spdlog::source_loc{ location.file, location.line, location.function }, logLevel, fmt, std::forward<Args>(args)...);
    }
} // namespace Bonsai

#endif //BONSAI_LOGGER_INL
