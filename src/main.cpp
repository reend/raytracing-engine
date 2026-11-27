#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <cstdint>

#include "core/Color.hpp"
#include "core/Framebuffer.hpp"
#include "raycasting/Map.hpp"
#include "raycasting/Player.hpp"

int main()
{
    constexpr int width = 800;
    constexpr int height = 600;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Raytracing Engine",
        width,
        height,
        0
    );

    if (!window)
    {
        std::cerr << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        nullptr
    );

    if (!renderer)
    {
        std::cerr << SDL_GetError() << '\n';
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height
    );

    if (!texture)
    {
        std::cerr << SDL_GetError() << '\n';

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();

        return 1;
    }

    Framebuffer framebuffer(width, height);

    raycasting::Player player;

    constexpr double moveSpeed = 2.5;
    std::uint64_t lastTime = SDL_GetTicksNS();

    bool running = true;

    while (running)
    {
        const std::uint64_t currentTime = SDL_GetTicksNS();
        const double deltaTime =
            static_cast<double>(currentTime - lastTime) / 1'000'000'000.0;
        lastTime = currentTime;

        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
        }

        const bool* keyboard = SDL_GetKeyboardState(nullptr);
        const double moveDistance = moveSpeed * deltaTime;

        if (keyboard[SDL_SCANCODE_W])
        {
            raycasting::movePlayer(player, moveDistance);
        }

        if (keyboard[SDL_SCANCODE_S])
        {
            raycasting::movePlayer(player, -moveDistance);
        }

        framebuffer.clear(packColor(10, 10, 10));

        raycasting::drawMap(framebuffer);
        raycasting::drawPlayer(framebuffer, player);

        SDL_UpdateTexture(
            texture,
            nullptr,
            framebuffer.data(),
            framebuffer.pitch()
        );

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);

        SDL_Delay(1);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}