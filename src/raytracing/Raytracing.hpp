#pragma once

#include "Camera.hpp"
#include "Sphere.hpp"
#include "core/Framebuffer.hpp"
#include "Light.hpp"

namespace raytracing
{
    class Raytracing
    {
    public:
        void render(Framebuffer& framebuffer) const;

    private:
        Camera camera_;

        Sphere sphere_{
            {0.0, 0.0, 5.0},
            1.0
        };

        Light light_{
            {-3.0, 4.0, 0.0},
            1.0
        };
    };
}