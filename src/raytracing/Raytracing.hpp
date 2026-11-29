#pragma once

#include "Camera.hpp"
#include "Sphere.hpp"
#include "core/Framebuffer.hpp"
#include "Light.hpp"
#include "core/Color.hpp"
#include "Plane.hpp"

#include <array>


namespace raytracing
{
    class Raytracing
    {
    public:
        void render(Framebuffer& framebuffer) const;

    private:
        Camera camera_;
        
        bool isInShadow(const Vec3& point, const Vec3& normal) const;

        static constexpr int maxReflectionDepth_ = 1;

        std::uint32_t traceRay(
            const Ray& ray,
            int depth
        ) const;

        static constexpr std::array spheres_{
            Sphere{
                {-1.0, 0.0, 5.0},
                1.0,
                packColor(200, 60, 60)
            },
            Sphere{
                {1.0, 0.0, 6.0},
                1.2,
                packColor(60, 100, 200)
            },
            Sphere{
                {0.0, 1.0, 8.0},
                1.5,
                packColor(60, 200, 100)
            }
        };

        Light light_{
            {-3.0, 4.0, 0.0},
            1.0
        };

        Plane plane_{
            {0.0, -1.2, 0.0},
            {0.0, 1.0, 0.0},
            packColor(150, 150, 150),
            0.4
        };
    };
}