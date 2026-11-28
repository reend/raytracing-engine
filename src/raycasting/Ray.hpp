#pragma once

#include "core/Vec2.hpp"

namespace raycasting
{
    enum class WallSide
    {
        X,
        Y
    };

    struct RayHit
    {
        Vec2 position;
        double distance;
        WallSide side;
        int wallType;
    };

    RayHit castRay(const Vec2& origin, const Vec2& direction);
}