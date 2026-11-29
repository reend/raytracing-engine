#include "Raytracing.hpp"
#include "core/Color.hpp"

namespace raytracing
{
    void Raytracing::render(Framebuffer& framebuffer) const
    {
        const int width = framebuffer.width();
        const int height = framebuffer.height();

        constexpr auto backgroundColor = packColor(30, 30, 30);
        constexpr auto sphereColor = packColor(200, 60, 60);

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
                    framebuffer.putPixel(x, y, sphereColor);
                }
            }
        }
    }
}