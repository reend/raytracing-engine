#pragma once

#include "core/Vec3.hpp"
#include "Ray.hpp"
#include <cstdint>

namespace raytracing
{
    struct Sphere
    {
        Vec3 center;
        double radius;
        std::uint32_t color;
    };

    bool intersectSphere(
    const Ray& ray,
    const Sphere& sphere,
    double& distance
    );

    Vec3 getSphereNormal(
    const Sphere& sphere,
    const Vec3& point
    );
}