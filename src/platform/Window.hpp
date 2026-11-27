#pragma once

#include <SDL3/SDL.h>

#include "core/Framebuffer.hpp"

class Window
{
public:
    Window(const char* title, int width, int height);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    void present(const Framebuffer& framebuffer);

private:
    void cleanup();

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    SDL_Texture* texture_ = nullptr;
};