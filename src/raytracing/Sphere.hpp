#pragma once

#include "core/Vec3.hpp"
#include "Ray.hpp"

namespace raytracing
{
    struct Sphere
    {
        Vec3 center;
        double radius;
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