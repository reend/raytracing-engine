#pragma once

#include "core/Framebuffer.hpp"
#include "core/Vec2.hpp"

namespace raycasting
{
    struct Player
    {
        Vec2 position{2.5, 3.5};
        Vec2 direction{1.0, 0.0};
    };

    void movePlayer(Player& player, double distance);

    void drawPlayer(
        Framebuffer& framebuffer,
        const Player& player,
        int scale
    );

    void rotatePlayer(Player& player, double angle);
}