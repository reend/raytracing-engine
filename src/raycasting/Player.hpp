#pragma once

#include "core/Framebuffer.hpp"

namespace raycasting
{
    struct Player
    {
        double x = 2.5;
        double y = 3.5;
    };

    void drawPlayer(
        Framebuffer& framebuffer,
        const Player& player
    );
}