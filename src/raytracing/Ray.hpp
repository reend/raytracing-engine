#pragma once

#include "core/Vec3.hpp"

namespace raytracing
{
    struct Ray
    {
        Vec3 origin;
        Vec3 direction;

        constexpr Vec3 at(double t) const
        {
            return origin + direction * t;
        }
    };
}