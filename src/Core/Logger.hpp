#pragma once
#ifndef BONSAI_LOGGER_HPP
#define BONSAI_LOGGER_HPP

#include <cstdint>
#include <spdlog/spdlog.h>
#include "Core/PlatformDefines.hpp"

#define BONSAI_LOG_LEVEL_TRACE      0
#define BONSAI_LOG_LEVEL_DEBUG      1
#define BONSAI_LOG_LEVEL_INFO       2
#define BONSAI_LOG_LEVEL_WARN       3
#define BONSAI_LOG_LEVEL_ERROR      4
#define BONSAI_LOG_LEVEL_CRITICAL   5
#define BONSAI_LOG_LEVEL_DISABLED   6

// Determine compile time log level based on build type
#if     !defined(BONSAI_ACTIVE_LOG_LEVEL)
    #define BONSAI_ACTIVE_LOG_LEVEL BONSAI_LOG_LEVEL_TRACE
#endif

namespace Bonsai
{
    template<typename... Args>
    using format_string_t = spdlog::format_string_t<Args...>;

    /// @brief Enumeration of log levels.
    enum class LogLevel : uint32_t
    {
        Trace       = 0,
        Debug       = 1,
        Info        = 2,
        Warn        = 3,
        Error       = 4,
        Critical    = 5,
        Disabled    = 6,
    };

    /// @brief Source location for logging.
    struct SourceLocation
    {
        char const* file = nullptr;
        int line = 0;
        char const* function = nullptr;
    };

    /// @brief The Logger class contains logging helpers.
    class Logger
    {
    public:
        /// @brief Default log level for Bonsai.
        static constexpr LogLevel DEFAULT_LOG_LEVEL = LogLevel::Trace;

        /// @brief Set the global log level.
        /// @param level Log level to set.
        static void SetLogLevel(LogLevel const& level);
        
        template<typename... Args>
        inline static void Log(LogLevel const& level, format_string_t<Args...> const& fmt, Args&&... args);

        template<typename... Args>
        inline static void Log(SourceLocation const& location, LogLevel const& level, format_string_t<Args...> const& fmt, Args&&... args);
    };
} // namespace Bonsai

#define BONSAI_FUNCTION_NAME        static_cast<char const*>(__FUNCTION__)
#define BONSAI_LOG(level, ...)      Bonsai::Logger::Log(Bonsai::SourceLocation{ __FILE__, __LINE__, BONSAI_FUNCTION_NAME }, level, __VA_ARGS__)

#if BONSAI_ACTIVE_LOG_LEVEL <= BONSAI_LOG_LEVEL_TRACE
    #define BONSAI_LOG_TRACE(...)       BONSAI_LOG(Bonsai::LogLevel::Trace, __VA_ARGS__)
#else
    #define BONSAI_LOG_TRACE(...)       ((void)0)
#endif
#if BONSAI_ACTIVE_LOG_LEVEL <= BONSAI_LOG_LEVEL_DEBUG
    #define BONSAI_LOG_DEBUG(...)       BONSAI_LOG(Bonsai::LogLevel::Debug, __VA_ARGS__)
#else
    #define BONSAI_LOG_DEBUG(...)       ((void)0)
#endif
#if BONSAI_ACTIVE_LOG_LEVEL <= BONSAI_LOG_LEVEL_INFO
    #define BONSAI_LOG_INFO(...)        BONSAI_LOG(Bonsai::LogLevel::Info, __VA_ARGS__)
#else
    #define BONSAI_LOG_INFO(...)        ((void)0)
#endif
#if BONSAI_ACTIVE_LOG_LEVEL <= BONSAI_LOG_LEVEL_WARN
    #define BONSAI_LOG_WARN(...)        BONSAI_LOG(Bonsai::LogLevel::Warn, __VA_ARGS__)
#else
    #define BONSAI_LOG_WARN(...)        ((void)0)
#endif
#if BONSAI_ACTIVE_LOG_LEVEL <= BONSAI_LOG_LEVEL_ERROR
    #define BONSAI_LOG_ERROR(...)       BONSAI_LOG(Bonsai::LogLevel::Error, __VA_ARGS__)
#else
    #define BONSAI_LOG_ERROR(...)       ((void)0)
#endif
#if BONSAI_ACTIVE_LOG_LEVEL <= BONSAI_LOG_LEVEL_CRITICAL
    #define BONSAI_LOG_CRITICAL(...)    BONSAI_LOG(Bonsai::LogLevel::Critical, __VA_ARGS__)
#else
    #define BONSAI_LOG_CRITICAL(...)    ((void)0)
#endif

#include "Logger.inl"
#endif //BONSAI_LOGGER_HPP
