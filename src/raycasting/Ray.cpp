#include "Ray.hpp"
#include "Map.hpp"

#include <cmath>
#include <limits>

namespace raycasting
{
    RayHit castRay(const Vec2& origin, const Vec2& direction)
    {
        int mapX = static_cast<int>(std::floor(origin.x));
        int mapY = static_cast<int>(std::floor(origin.y));

        const double infinity =
            std::numeric_limits<double>::infinity();

        const double deltaDistX = direction.x == 0.0
            ? infinity
            : std::abs(1.0 / direction.x);

        const double deltaDistY = direction.y == 0.0
            ? infinity
            : std::abs(1.0 / direction.y);

        const int stepX = direction.x < 0.0 ? -1 : 1;
        const int stepY = direction.y < 0.0 ? -1 : 1;

        double sideDistX = direction.x == 0.0
            ? infinity
            : (direction.x < 0.0
                ? origin.x - mapX
                : mapX + 1.0 - origin.x) * deltaDistX;

        double sideDistY = direction.y == 0.0
            ? infinity
            : (direction.y < 0.0
                ? origin.y - mapY
                : mapY + 1.0 - origin.y) * deltaDistY;

        double distance = 0.0;
        WallSide side = WallSide::X;

        while (getMapCell(mapX, mapY) == 0)
        {
            if (sideDistX < sideDistY)
            {
                distance = sideDistX;
                sideDistX += deltaDistX;
                mapX += stepX;
                side = WallSide::X;
            }
            else
            {
                distance = sideDistY;
                sideDistY += deltaDistY;
                mapY += stepY;
                side = WallSide::Y;
            }
        }

        const Vec2 position{
            origin.x + direction.x * distance,
            origin.y + direction.y * distance
        };

        return {position, distance, side, getMapCell(mapX, mapY)};
    }
}