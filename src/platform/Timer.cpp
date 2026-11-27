#include "Timer.hpp"

#include <SDL3/SDL.h>

Timer::Timer()
    : lastTime_(SDL_GetTicksNS())
{
}

double Timer::tick()
{
    const std::uint64_t currentTime = SDL_GetTicksNS();

    const double deltaTime =
        static_cast<double>(currentTime - lastTime_)
        / 1'000'000'000.0;

    lastTime_ = currentTime;

    return deltaTime;
}