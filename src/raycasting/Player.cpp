#include "Player.hpp"
#include "Map.hpp"

#include "core/Color.hpp"

namespace raycasting
{
    void movePlayer(Player& player, double distance)
    {
        player.position.x += player.direction.x * distance;
        player.position.y += player.direction.y * distance;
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