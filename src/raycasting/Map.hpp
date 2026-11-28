#pragma once

#include "core/Framebuffer.hpp"

namespace raycasting
{
    inline constexpr int mapWidth = 10;
    inline constexpr int mapHeight = 8;
    inline constexpr int tileSize = 64;

    int getMapCell(int x, int y);
    bool isWall(double x, double y);

    std::uint32_t getWallColor(int wallType);

    void drawMap2D(
        Framebuffer& framebuffer,
        int scale = tileSize
    );
}