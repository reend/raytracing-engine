#include "Application.hpp"

#include <SDL3/SDL.h>

#include "core/Framebuffer.hpp"
#include "platform/Window.hpp"
#include "platform/Input.hpp"
#include "platform/Timer.hpp"

#include "raycasting/Raycasting.hpp"
#include "raytracing/Raytracing.hpp"

int Application::run()
{
    Window window("Raytracing Engine", width_, height_);

    Input input;
    Timer timer;
    Framebuffer framebuffer(width_, height_);

    raycasting::Raycasting raycaster;
    raytracing::Raytracing raytracer;

    bool useRaytracing = false;
    bool wasTabDown = false;

    while (!input.shouldQuit())
    {
        input.update();

        if (input.shouldQuit())
        {
            break;
        }

        const double deltaTime = timer.tick();

        const bool tabDown = input.isKeyDown(SDL_SCANCODE_TAB);

        if (tabDown && !wasTabDown)
        {
            useRaytracing = !useRaytracing;
        }

        wasTabDown = tabDown;

        if (useRaytracing)
        {
            raytracer.render(framebuffer);
        }
        else
        {
            raycaster.update(input, deltaTime);
            raycaster.render(framebuffer);
        }

        window.present(framebuffer);

        SDL_Delay(1);
    }

    return 0;
}