#pragma once

#include "core/Vec3.hpp"

namespace raytracing
{
    struct Light
    {
        Vec3 position;
        double intensity;
    };
}