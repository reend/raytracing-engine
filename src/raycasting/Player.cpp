#include "Player.hpp"
#include "Map.hpp"
#include "core/Color.hpp"

#include <cmath>

namespace raycasting
{
    void movePlayer(Player& player, double distance)
    {
        const Vec2 newPosition{
            player.position.x + player.direction.x * distance,
            player.position.y + player.direction.y * distance
        };

        if (!isWall(newPosition.x, player.position.y))
        {
            player.position.x = newPosition.x;
        }

        if (!isWall(player.position.x, newPosition.y))
        {
            player.position.y = newPosition.y;
        }
    }

    void rotatePlayer(Player& player, double angle)
    {
        const double cosAngle = std::cos(angle);
        const double sinAngle = std::sin(angle);

        const Vec2 direction = player.direction;

        player.direction.x =
            direction.x * cosAngle - direction.y * sinAngle;

        player.direction.y =
            direction.x * sinAngle + direction.y * cosAngle;
    }

    void drawPlayer(
        Framebuffer& framebuffer,
        const Player& player)
    {
        constexpr int playerSize = 12;

        const int screenX = static_cast<int>(
            player.position.x * tileSize
        );

        const int screenY = static_cast<int>(
            player.position.y * tileSize
        );

        framebuffer.drawRect(
            screenX - playerSize / 2,
            screenY - playerSize / 2,
            playerSize,
            playerSize,
            packColor(255, 0, 0)
        );

        constexpr double directionLength = 0.75;

        const Vec2 endPosition{
            player.position.x + player.direction.x * directionLength,
            player.position.y + player.direction.y * directionLength
        };

        const int endX = static_cast<int>(
            endPosition.x * tileSize
        );

        const int endY = static_cast<int>(
            endPosition.y * tileSize
        );

        framebuffer.drawLine(
            screenX,
            screenY,
            endX,
            endY,
            packColor(0, 255, 0)
        );
    }
}