#include "Sphere.hpp"

#include <cmath>

namespace raytracing
{
    bool intersectSphere(
        const Ray& ray,
        const Sphere& sphere,
        double& distance
    )
    {
        const Vec3 oc = ray.origin - sphere.center;

        const double a = dot(ray.direction, ray.direction);
        const double b = 2.0 * dot(oc, ray.direction);
        const double c = dot(oc, oc) -
                         sphere.radius * sphere.radius;

        const double discriminant = b * b - 4.0 * a * c;

        if (discriminant < 0.0)
        {
            return false;
        }

        const double sqrtD = std::sqrt(discriminant);

        const double t1 = (-b - sqrtD) / (2.0 * a);
        const double t2 = (-b + sqrtD) / (2.0 * a);

        if (t1 > 0.0)
        {
            distance = t1;
            return true;
        }

        if (t2 > 0.0)
        {
            distance = t2;
            return true;
        }

        return false;
    }

    Vec3 getSphereNormal(
    const Sphere& sphere,
    const Vec3& point
    )
    {
        return normalize(point - sphere.center);
    }
}