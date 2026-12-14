#pragma once
#ifndef BONSAI_MEMORY_HPP
#define BONSAI_MEMORY_HPP

#define BONSAI_KiB_TO_BYTES(kibibytes)  ((kibibytes) << 10)
#define BONSAI_MiB_TO_BYTES(mibibytes)  ((mibibytes) << 20)
#define BONSAI_GiB_TO_BYTES(gibibytes)  ((gibibytes) << 30)

#define BONSAI_BYTES_TO_KiB(bytes)  ((bytes) >> 10)
#define BONSAI_BYTES_TO_MiB(bytes)  ((bytes) >> 20)
#define BONSAI_BYTES_TO_GiB(bytes)  ((bytes) >> 30)

/// @brief Get the number of bytes for a KibiByte value.
/// @param value Value to convert to bytes.
/// @return The number of bytes.
constexpr unsigned long long operator""_KiB(unsigned long long value)
{
    return BONSAI_KiB_TO_BYTES(value);
}

/// @brief Get the number of bytes for a MibiByte value.
/// @param value Value to convert to bytes.
/// @return The number of bytes.
constexpr unsigned long long operator""_MiB(unsigned long long value)
{
    return BONSAI_MiB_TO_BYTES(value);
}

/// @brief Get the number of bytes for a GibiBbyte value.
/// @param value Value to convert to bytes.
/// @return The number of bytes.
constexpr unsigned long long operator""_GiB(unsigned long long value)
{
    return BONSAI_GiB_TO_BYTES(value);
}

#endif //BONSAI_MEMORY_HPP
