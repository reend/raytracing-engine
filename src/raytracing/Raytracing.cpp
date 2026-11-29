#include "Raytracing.hpp"
#include "core/Color.hpp"

#include <algorithm>
#include <limits>
#include <cmath>

namespace raytracing
{
    bool Raytracing::isInShadow(
        const Vec3& point,
        const Vec3& normal
    ) const
    {
        constexpr double shadowBias = 1e-4;

        const Vec3 origin = point + normal * shadowBias;

        const Vec3 toLight = light_.position - origin;
        const double lightDistance = length(toLight);

        const Ray shadowRay{
            origin,
            normalize(toLight)
        };

        for (const Sphere& sphere : spheres_)
        {
            double distance = 0.0;

            if (intersectSphere(shadowRay, sphere, distance) &&
                distance < lightDistance)
            {
                return true;
            }
        }

        return false;
    }

        std::uint32_t Raytracing::traceRay(
        const Ray& ray,
        int depth
    ) const
    {
        constexpr auto backgroundColor = packColor(30, 30, 30);
        constexpr double ambient = 0.15;
        constexpr double specularStrength = 0.5;
        constexpr double shininess = 32.0;
        constexpr double reflectionBias = 1e-4;

        double closestDistance =
            std::numeric_limits<double>::infinity();

        const Sphere* closestSphere = nullptr;

        for (const Sphere& sphere : spheres_)
        {
            double distance = 0.0;

            if (intersectSphere(ray, sphere, distance) &&
                distance < closestDistance)
            {
                closestDistance = distance;
                closestSphere = &sphere;
            }
        }

        double planeDistance = 0.0;

        const bool hitPlane =
            intersectPlane(ray, plane_, planeDistance) &&
            planeDistance < closestDistance;

        if (!hitPlane && closestSphere == nullptr)
        {
            return backgroundColor;
        }

        if (hitPlane)
        {
            closestDistance = planeDistance;
        }

        const Vec3 point = ray.at(closestDistance);

        const Vec3 normal = hitPlane
            ? plane_.normal
            : getSphereNormal(*closestSphere, point);

        const auto baseColor = hitPlane
            ? plane_.color
            : closestSphere->color;

        const Vec3 lightDirection = normalize(
            light_.position - point
        );

        const bool inShadow = isInShadow(point, normal);

        const double diffuse = inShadow
            ? 0.0
            : std::max(0.0, dot(normal, lightDirection));

        const Vec3 viewDirection = ray.direction * -1.0;

        const Vec3 reflectedLight = reflect(
            lightDirection * -1.0,
            normal
        );

        const double specular = (inShadow || diffuse <= 0.0)
            ? 0.0
            : specularStrength * std::pow(
                std::max(0.0, dot(viewDirection, reflectedLight)),
                shininess
            );

        const double surfaceBrightness = std::clamp(
            ambient + diffuse * light_.intensity,
            0.0,
            1.0
        );

        constexpr auto highlightColor = packColor(255, 255, 255);

        const auto color = mixColors(
            shadeColor(baseColor, surfaceBrightness),
            highlightColor,
            std::clamp(specular * light_.intensity, 0.0, 1.0)
        );

        const double reflectivity = hitPlane
            ? plane_.reflectivity
            : 0.0;

        if (depth <= 0 || reflectivity <= 0.0)
        {
            return color;
        }

        const Ray reflectedRay{
            point + normal * reflectionBias,
            normalize(reflect(ray.direction, normal))
        };

        const auto reflectedColor = traceRay(
            reflectedRay,
            depth - 1
        );

        return mixColors(
            color,
            reflectedColor,
            reflectivity
        );
    }

    void Raytracing::render(Framebuffer& framebuffer) const
    {
        const int width = framebuffer.width();
        const int height = framebuffer.height();

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                const Ray ray = camera_.getRay(
                    x, y, width, height
                );

                const auto color = traceRay(
                    ray,
                    maxReflectionDepth_
                );

                framebuffer.putPixel(x, y, color);
            }
        }
    }
}