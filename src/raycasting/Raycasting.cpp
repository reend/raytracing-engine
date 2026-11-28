#include "Raycasting.hpp"
#include "Map.hpp"
#include "core/Color.hpp"
#include "Ray.hpp"

#include <cmath>
#include <numbers>

namespace raycasting
{
    void Raycasting::update(const Input& input, double deltaTime)
    {
        const double moveDistance = moveSpeed_ * deltaTime;
        const double rotationAngle = rotationSpeed_ * deltaTime;

        if (input.isKeyDown(SDL_SCANCODE_W))
        {
            movePlayer(player_, moveDistance);
        }

        if (input.isKeyDown(SDL_SCANCODE_S))
        {
            movePlayer(player_, -moveDistance);
        }

        if (input.isKeyDown(SDL_SCANCODE_A))
        {
            rotatePlayer(player_, -rotationAngle);
        }

        if (input.isKeyDown(SDL_SCANCODE_D))
        {
            rotatePlayer(player_, rotationAngle);
        }
    }

    void Raycasting::render(Framebuffer& framebuffer) const
    {
        framebuffer.clear(packColor(10, 10, 10));

        drawMap(framebuffer);

        const double fovRadians =
            fov_ * std::numbers::pi / 180.0;

        const double playerAngle = std::atan2(
            player_.direction.y,
            player_.direction.x
        );

        const double startAngle = playerAngle - fovRadians / 2.0;
        const double angleStep = fovRadians / (rayCount_ - 1);

        for (int i = 0; i < rayCount_; ++i)
        {
            const double rayAngle = startAngle + i * angleStep;

            const Vec2 rayDirection{
                std::cos(rayAngle),
                std::sin(rayAngle)
            };

            const RayHit hit = castRay(
                player_.position,
                rayDirection
            );

            framebuffer.drawLine(
                static_cast<int>(player_.position.x * tileSize),
                static_cast<int>(player_.position.y * tileSize),
                static_cast<int>(hit.position.x * tileSize),
                static_cast<int>(hit.position.y * tileSize),
                packColor(255, 255, 0)
            );
        }

        drawPlayer(framebuffer, player_);
    }
}