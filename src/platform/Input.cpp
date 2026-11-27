#include "Input.hpp"

void Input::update()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            shouldQuit_ = true;
        }
    }
}

bool Input::isKeyDown(SDL_Scancode key) const
{
    const bool* keyboard = SDL_GetKeyboardState(nullptr);

    return keyboard[key];
}

bool Input::shouldQuit() const
{
    return shouldQuit_;
}