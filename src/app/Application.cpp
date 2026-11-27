#include "Application.hpp"

#include <SDL3/SDL.h>

#include "core/Framebuffer.hpp"

#include "platform/Window.hpp"
#include "platform/Input.hpp"
#include "platform/Timer.hpp"

#include "raycasting/Raycasting.hpp"

int Application::run()
{
    Window window("Raytracing Engine", width_, height_);
    Input input;

    Framebuffer framebuffer(width_, height_);

    raycasting::Raycasting raycaster;

    Timer timer;

    while (!input.shouldQuit())
    {
        input.update();

        if (input.shouldQuit())
        {
            break;
        }

        const double deltaTime = timer.tick();

        raycaster.update(input, deltaTime);
        raycaster.render(framebuffer);

        window.present(framebuffer);

        SDL_Delay(1);
    }

    return 0;
}