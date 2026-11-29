#include "Application.hpp"

#include <SDL3/SDL.h>

#include "core/Framebuffer.hpp"

#include "platform/Window.hpp"
#include "platform/Input.hpp"
#include "raytracing/Raytracing.hpp"

int Application::run()
{
    Window window("Raytracing Engine", width_, height_);
    Input input;

    Framebuffer framebuffer(width_, height_);

    raytracing::Raytracing raytracer;

    while (!input.shouldQuit())
    {
        input.update();

        if (input.shouldQuit())
        {
            break;
        }

        raytracer.render(framebuffer);

        window.present(framebuffer);

        SDL_Delay(1);
    }

    return 0;
}