#include "Plane.hpp"
#include <cmath>

namespace raytracing
{
    bool intersectPlane(
        const Ray& ray,
        const Plane& plane,
        double& distance
    )
    {
        constexpr double epsilon = 1e-6;

        const double denominator = dot(
            ray.direction,
            plane.normal
        );

        if (std::abs(denominator) < epsilon)
        {
            return false;
        }

        const double t = dot(
            plane.point - ray.origin,
            plane.normal
        ) / denominator;

        if (t <= 0.0)
        {
            return false;
        }

        distance = t;
        return true;
    }
}