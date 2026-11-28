#pragma once

#include "Player.hpp"
#include "core/Framebuffer.hpp"
#include "platform/Input.hpp"

namespace raycasting
{
    class Raycasting
    {
    public:
        void update(const Input& input, double deltaTime);
        void render2D(
            Framebuffer& framebuffer,
            int scale
        ) const;
        void render(Framebuffer& framebuffer) const;

    private:
        Player player_;

        static constexpr double moveSpeed_ = 2.5;
        static constexpr double rotationSpeed_ = 2.0;

        static constexpr double fov_ = 60.0;
        static constexpr int rayCount2D_ = 120;

        static constexpr int minimapTileSize_ = 16;
    };
}