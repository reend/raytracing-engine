#pragma once

#include <cstdint>

constexpr std::uint32_t packColor(
    std::uint8_t r,
    std::uint8_t g,
    std::uint8_t b,
    std::uint8_t a = 255)
{
    return (static_cast<std::uint32_t>(r) << 24)
         | (static_cast<std::uint32_t>(g) << 16)
         | (static_cast<std::uint32_t>(b) << 8)
         |  static_cast<std::uint32_t>(a);
}

inline std::uint32_t shadeColor(
    std::uint32_t color,
    double brightness
)
{
    constexpr std::uint32_t channelMask = 0xFF;

    const auto r = (color >> 24) & channelMask;
    const auto g = (color >> 16) & channelMask;
    const auto b = (color >> 8) & channelMask;
    const auto a = color & channelMask;

    return packColor(
        static_cast<std::uint8_t>(r * brightness),
        static_cast<std::uint8_t>(g * brightness),
        static_cast<std::uint8_t>(b * brightness),
        static_cast<std::uint8_t>(a)
    );
}

inline std::uint32_t mixColors(
    std::uint32_t first,
    std::uint32_t second,
    double factor
)
{
    constexpr std::uint32_t channelMask = 0xFF;

    const auto mixChannel = [=](int shift)
    {
        const auto a = (first >> shift) & channelMask;
        const auto b = (second >> shift) & channelMask;

        return static_cast<std::uint8_t>(
            a * (1.0 - factor) + b * factor
        );
    };

    return packColor(
        mixChannel(24),
        mixChannel(16),
        mixChannel(8)
    );
}