#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <iostream>
#include <cstdint>
#include <vector>
#include <algorithm>

constexpr int width = 800;
constexpr int height = 600;

constexpr std::uint32_t packColor(
    std::uint8_t r,
    std::uint8_t g,
    std::uint8_t b,
    std::uint8_t a = 255)
{
    return (static_cast<std::uint32_t>(r) << 24)
         | (static_cast<std::uint32_t>(g) << 16)
         | (static_cast<std::uint32_t>(b) << 8)
         |  static_cast<std::uint32_t>(a);
}

void putPixel(
    std::vector<std::uint32_t>& framebuffer,
    int width,
    int height,
    int x,
    int y,
    std::uint32_t color)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return;

    framebuffer[y * width + x] = color;
}

void clear(
    std::vector<std::uint32_t>& framebuffer,
    std::uint32_t color)
{
    std::fill(
        framebuffer.begin(),
        framebuffer.end(),
        color
    );
}

void drawRect(
    std::vector<std::uint32_t>& framebuffer,
    int width,
    int height,
    int x,
    int y,
    int rectWidth,
    int rectHeight,
    std::uint32_t color)
{
    for (int dy = 0; dy < rectHeight; ++dy)
    {
        for (int dx = 0; dx < rectWidth; ++dx)
        {
            putPixel(
                framebuffer,
                width,
                height,
                x + dx,
                y + dy,
                color
            );
        }
    }
}

int main()
{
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

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer)
    {
        std::cerr << SDL_GetError() << '\n';
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    std::cout << "Renderer: "
              << SDL_GetRendererName(renderer) << std::endl;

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

    std::vector<std::uint32_t> framebuffer(width * height);

    clear(framebuffer, packColor(20, 20, 20));

    drawRect(
        framebuffer, width, height,
        100, 100, 200, 150,
        packColor(255, 0, 0)
    );

    drawRect(
        framebuffer, width, height,
        350, 200, 200, 150,
        packColor(0, 255, 0)
    );

    drawRect(
        framebuffer, width, height,
        600, 400, 150, 150,
        packColor(0, 0, 255)
    );

    bool running = true;

    while (running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
        }

        SDL_UpdateTexture(
            texture,
            nullptr,
            framebuffer.data(),
            width * sizeof(std::uint32_t)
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