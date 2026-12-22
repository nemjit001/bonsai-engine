#pragma once
#ifndef BONSAI_LOGGER_HPP
#define BONSAI_LOGGER_HPP

// Determine compile time log level based on build type
#include "Core/PlatformDefines.hpp"
#if     BONSAI_BUILD_TYPE_DEBUG
    #define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_TRACE
#elif   BONSAI_BUILD_TYPE_RELEASE
    #define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_INFO
#endif

#include <spdlog/spdlog.h>

namespace Bonsai
{
    /// @brief The Logger class contains logging helpers.
    class Logger
    {
    public:
        /// @brief Default log level for Bonsai.
        static constexpr spdlog::level::level_enum DEFAULT_LOG_LEVEL = spdlog::level::trace;
    };
} // namespace Bonsai

#define BONSAI_LOG_TRACE(...)       SPDLOG_TRACE(__VA_ARGS__)
#define BONSAI_LOG_DEBUG(...)       SPDLOG_DEBUG(__VA_ARGS__)
#define BONSAI_LOG_INFO(...)        SPDLOG_INFO(__VA_ARGS__)
#define BONSAI_LOG_WARN(...)        SPDLOG_WARN(__VA_ARGS__)
#define BONSAI_LOG_ERROR(...)       SPDLOG_ERROR(__VA_ARGS__)
#define BONSAI_LOG_CRITICAL(...)    SPDLOG_CRITICAL(__VA_ARGS__)

#endif //BONSAI_LOGGER_HPP
