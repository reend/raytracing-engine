#include "Camera.hpp"

namespace raytracing
{
    Ray Camera::getRay(
        int x,
        int y,
        int width,
        int height
    ) const
    {
        const double aspectRatio =
            static_cast<double>(width) / height;

        const double viewportWidth =
            viewportHeight_ * aspectRatio;

        const double u =
            (x + 0.5) / width;

        const double v =
            (y + 0.5) / height;

        const Vec3 direction{
            (u - 0.5) * viewportWidth,
            (0.5 - v) * viewportHeight_,
            focalLength_
        };

        return {
            position_,
            normalize(direction)
        };
    }
}