#pragma once

#include <cstdint>
#include "Ray.hpp"

namespace raytracing
{
    struct Plane
    {
        Vec3 point;
        Vec3 normal;
        std::uint32_t color;
        double reflectivity;
    };

    bool intersectPlane(
        const Ray& ray,
        const Plane& plane,
        double& distance
    );
}