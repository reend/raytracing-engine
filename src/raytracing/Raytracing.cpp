#include "Raytracing.hpp"
#include "core/Color.hpp"
#include <algorithm>

namespace raytracing
{
    void Raytracing::render(Framebuffer& framebuffer) const
    {
        const int width = framebuffer.width();
        const int height = framebuffer.height();

        constexpr auto backgroundColor = packColor(30, 30, 30);
        constexpr auto sphereColor = packColor(200, 60, 60);
        constexpr double ambient = 0.15;

        framebuffer.clear(backgroundColor);

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                const Ray ray = camera_.getRay(
                    x, y, width, height
                );

                double distance = 0.0;

                if (intersectSphere(ray, sphere_, distance))
                {
                    const Vec3 point = ray.at(distance);

                    const Vec3 normal = getSphereNormal(
                        sphere_,
                        point
                    );

                    const Vec3 lightDirection = normalize(
                        light_.position - point
                    );

                    const double diffuse = std::max(
                        0.0,
                        dot(normal, lightDirection)
                    );

                    const double brightness = std::clamp(
                        ambient + diffuse * light_.intensity,
                        0.0,
                        1.0
                    );

                    const auto color = shadeColor(
                        sphereColor,
                        brightness
                    );

                    framebuffer.putPixel(x, y, color);
                }
            }
        }
    }
}