#include "Window.hpp"

#include <stdexcept>
#include <string>

Window::Window(const char* title, int width, int height)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        throw std::runtime_error(SDL_GetError());
    }

    try
    {
        window_ = SDL_CreateWindow(
            title,
            width,
            height,
            0
        );

        if (!window_)
        {
            throw std::runtime_error(SDL_GetError());
        }

        renderer_ = SDL_CreateRenderer(window_, nullptr);

        if (!renderer_)
        {
            throw std::runtime_error(SDL_GetError());
        }

        texture_ = SDL_CreateTexture(
            renderer_,
            SDL_PIXELFORMAT_RGBA8888,
            SDL_TEXTUREACCESS_STREAMING,
            width,
            height
        );

        if (!texture_)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }
    catch (...)
    {
        cleanup();
        throw;
    }
}

Window::~Window()
{
    cleanup();
}

void Window::cleanup()
{
    if (texture_)
    {
        SDL_DestroyTexture(texture_);
        texture_ = nullptr;
    }

    if (renderer_)
    {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }

    if (window_)
    {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }

    SDL_Quit();
}

void Window::present(const Framebuffer& framebuffer)
{
    SDL_UpdateTexture(
        texture_,
        nullptr,
        framebuffer.data(),
        framebuffer.pitch()
    );

    SDL_RenderClear(renderer_);

    SDL_RenderTexture(renderer_, texture_, nullptr, nullptr);

    constexpr char text[] = "Press Tab to change";
    constexpr float textY = 10.0f;

    constexpr float textWidth =
        (sizeof(text) - 1) * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;

    const float textX =
        (framebuffer.width() - textWidth) / 2.0f;

    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);

    SDL_RenderDebugText(renderer_, textX, textY, text);

    SDL_RenderPresent(renderer_);
}