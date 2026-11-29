#include "Raytracing.hpp"
#include "core/Color.hpp"

namespace raytracing
{
    void Raytracing::render(Framebuffer& framebuffer) const
    {
        const int width = framebuffer.width();
        const int height = framebuffer.height();

        constexpr auto backgroundColor = packColor(30, 30, 30);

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

                    constexpr double maxChannel = 255.0;

                    const auto color = packColor(
                        static_cast<std::uint8_t>(
                            (normal.x + 1.0) / 2.0 * maxChannel
                        ),
                        static_cast<std::uint8_t>(
                            (normal.y + 1.0) / 2.0 * maxChannel
                        ),
                        static_cast<std::uint8_t>(
                            (normal.z + 1.0) / 2.0 * maxChannel
                        )
                    );

                    framebuffer.putPixel(x, y, color);
                }
            }
        }
    }
}