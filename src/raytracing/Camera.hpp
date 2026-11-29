#pragma once

#include "Ray.hpp"

namespace raytracing
{
    class Camera
    {
    public:
        Ray getRay(
            int x,
            int y,
            int width,
            int height
        ) const;

    private:
        Vec3 position_{0.0, 0.0, 0.0};

        static constexpr double viewportHeight_ = 2.0;
        static constexpr double focalLength_ = 1.0;
    };
}