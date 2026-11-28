#include "Map.hpp"
#include "core/Color.hpp"

#include <array>
#include <cmath>

namespace raycasting
{
    namespace
    {
        constexpr std::array<int, mapWidth * mapHeight> worldMap = {
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
            1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
            1, 0, 1, 1, 0, 0, 0, 0, 0, 1,
            1, 0, 0, 0, 0, 0, 1, 0, 0, 1,
            1, 0, 0, 0, 0, 0, 1, 0, 0, 1,
            1, 0, 0, 1, 0, 0, 0, 0, 0, 1,
            1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1
        };
    }

    int getMapCell(int x, int y)
    {
        if (x < 0 || x >= mapWidth ||
            y < 0 || y >= mapHeight)
        {
            return 1;
        }

        return worldMap[y * mapWidth + x];
    }

    bool isWall(double x, double y)
    {
        const int mapX = static_cast<int>(std::floor(x));
        const int mapY = static_cast<int>(std::floor(y));

        return getMapCell(mapX, mapY) != 0;
    }

    void drawMap2D(Framebuffer& framebuffer, int scale)
    {
        for (int y = 0; y < mapHeight; ++y)
        {
            for (int x = 0; x < mapWidth; ++x)
            {
                const auto color = getMapCell(x, y) != 0
                    ? packColor(120, 120, 120)
                    : packColor(30, 30, 30);

                framebuffer.drawRect(
                    x * scale,
                    y * scale,
                    scale - 1,
                    scale - 1,
                    color
                );
            }
        }
    }
}