#include "Raycasting.hpp"
#include "Map.hpp"
#include "core/Color.hpp"
#include "Ray.hpp"

#include <cmath>
#include <numbers>
#include <algorithm>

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

    void Raycasting::render2D(Framebuffer& framebuffer, int scale) const
    {
        drawMap2D(framebuffer, scale);

        const double fovRadians =
            fov_ * std::numbers::pi / 180.0;

        const double playerAngle = std::atan2(
            player_.direction.y,
            player_.direction.x
        );

        const double startAngle = playerAngle - fovRadians / 2.0;
        const double angleStep = fovRadians / (rayCount2D_ - 1);

        for (int i = 0; i < rayCount2D_; ++i)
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
                static_cast<int>(player_.position.x * scale),
                static_cast<int>(player_.position.y * scale),
                static_cast<int>(hit.position.x * scale),
                static_cast<int>(hit.position.y * scale),
                packColor(255, 255, 0)
            );
        }

        drawPlayer(framebuffer, player_, scale);
    }

    void Raycasting::render(Framebuffer& framebuffer) const
    {
        const int width = framebuffer.width();
        const int height = framebuffer.height();
        const int halfHeight = height / 2;

        constexpr auto ceilingColor = packColor(50, 50, 50);
        constexpr auto floorColor = packColor(80, 80, 80);
        constexpr double sideBrightnessX = 1.0;
        constexpr double sideBrightnessY = 2.0 / 3.0;

        constexpr double minDistance = 0.001;
        constexpr double shadingFactor = 0.15;
        constexpr double minBrightness = 0.2;

        framebuffer.clear(ceilingColor);

        framebuffer.drawRect(
            0,
            halfHeight,
            width,
            height - halfHeight,
            floorColor
        );

        const double fovRadians =
            fov_ * std::numbers::pi / 180.0;

        const double playerAngle = std::atan2(
            player_.direction.y,
            player_.direction.x
        );

        const double startAngle = playerAngle - fovRadians / 2.0;
        const double angleStep = fovRadians / width;

        const double projectionDistance =
            (width / 2.0) / std::tan(fovRadians / 2.0);

        for (int x = 0; x < width; ++x)
        {
            const double rayAngle =
                startAngle + (x + 0.5) * angleStep;

            const Vec2 rayDirection{
                std::cos(rayAngle),
                std::sin(rayAngle)
            };

            const RayHit hit = castRay(
                player_.position,
                rayDirection
            );

            const double correctedDistance = std::max(
                hit.distance * std::cos(rayAngle - playerAngle),
                minDistance
            );

            const double wallHeight =
                projectionDistance / correctedDistance;

            const int wallTop = static_cast<int>(
                std::max(0.0, halfHeight - wallHeight / 2.0)
            );

            const int wallBottom = static_cast<int>(
                std::min(
                    static_cast<double>(height - 1),
                    halfHeight + wallHeight / 2.0
                )
            );

            const auto baseColor = getWallColor(hit.wallType);

            const double sideBrightness = hit.side == WallSide::X
                ? sideBrightnessX
                : sideBrightnessY;

            const double brightness = std::max(
                1.0 / (1.0 + hit.distance * shadingFactor),
                minBrightness
            );

            const auto wallColor = shadeColor(
                baseColor,
                brightness * sideBrightness
            );

            framebuffer.drawLine(
                x,
                wallTop,
                x,
                wallBottom,
                wallColor
            );
        }

        render2D(framebuffer, minimapTileSize_);
    }
}