#include "Raycasting.hpp"
#include "Map.hpp"
#include "core/Color.hpp"

namespace raycasting
{
    void Raycasting::update(
        const Input& input,
        double deltaTime
    )
    {
        const double moveDistance = moveSpeed_ * deltaTime;

        if (input.isKeyDown(SDL_SCANCODE_W))
        {
            movePlayer(player_, moveDistance);
        }

        if (input.isKeyDown(SDL_SCANCODE_S))
        {
            movePlayer(player_, -moveDistance);
        }
    }

    void Raycasting::render(Framebuffer& framebuffer) const
    {
        framebuffer.clear(packColor(10, 10, 10));

        drawMap(framebuffer);
        drawPlayer(framebuffer, player_);
    }
}