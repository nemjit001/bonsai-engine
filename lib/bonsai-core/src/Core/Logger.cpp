#include "Logger.hpp"

#include <spdlog/spdlog.h>

namespace Bonsai
{
    void Logger::SetLogLevel(LogLevel const& level)
    {
        spdlog::set_level(static_cast<spdlog::level::level_enum>(level));
    }
} // namespace Bonsai
