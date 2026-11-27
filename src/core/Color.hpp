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