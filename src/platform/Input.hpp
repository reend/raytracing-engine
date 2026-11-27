#pragma once

#include <SDL3/SDL.h>

class Input
{
public:
    void update();

    bool isKeyDown(SDL_Scancode key) const;
    bool shouldQuit() const;

private:
    bool shouldQuit_ = false;
};