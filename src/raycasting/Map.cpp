#include "Map.hpp"
#include "core/Color.hpp"

#include <array>
#include <cmath>

namespace raycasting
{
    namespace
    {
        constexpr std::array<int, mapWidth * mapHeight> worldMap = {
            1,1,1,1,1,1,1,1,1,1,
            1,0,0,0,0,0,0,0,0,1,
            1,0,2,2,0,0,0,0,0,1,
            1,0,0,0,0,0,3,0,0,1,
            1,0,0,0,0,0,3,0,0,1,
            1,0,0,2,0,0,0,0,0,1,
            1,0,0,0,0,0,0,0,0,1,
            1,1,1,1,1,1,1,1,1,1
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

    std::uint32_t getWallColor(int wallType)
    {
        switch (wallType)
        {
            case 1:
                return packColor(180, 180, 180);

            case 2:
                return packColor(200, 60, 60);

            case 3:
                return packColor(60, 100, 200);

            default:
                return packColor(30, 30, 30);
        }
    }

    void drawMap2D(Framebuffer& framebuffer, int scale)
    {
        for (int y = 0; y < mapHeight; ++y)
        {
            for (int x = 0; x < mapWidth; ++x)
            {
                const auto color = getWallColor(getMapCell(x, y));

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