#pragma once

#include "core/Vec2.hpp"

namespace raycasting
{
    struct RayHit
    {
        Vec2 position;
        double distance;
    };

    RayHit castRay(const Vec2& origin, const Vec2& direction);
}