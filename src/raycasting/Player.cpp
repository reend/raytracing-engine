#include "Player.hpp"
#include "Map.hpp"

#include "core/Color.hpp"

namespace raycasting
{
    void drawPlayer(
        Framebuffer& framebuffer,
        const Player& player)
    {
        constexpr int playerSize = 12;

        const int screenX = static_cast<int>(
            player.x * tileSize
        );

        const int screenY = static_cast<int>(
            player.y * tileSize
        );

        framebuffer.drawRect(
            screenX - playerSize / 2,
            screenY - playerSize / 2,
            playerSize,
            playerSize,
            packColor(255, 0, 0)
        );
    }
}