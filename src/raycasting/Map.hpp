#pragma once

#include "core/Framebuffer.hpp"

namespace raycasting
{
    inline constexpr int mapWidth = 10;
    inline constexpr int mapHeight = 8;
    inline constexpr int tileSize = 64;

    int getMapCell(int x, int y);

    void drawMap(Framebuffer& framebuffer);
}