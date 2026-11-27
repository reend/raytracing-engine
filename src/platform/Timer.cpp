#include "Timer.hpp"

#include <SDL3/SDL.h>


constexpr double nanosecondsPerSecond = 1'000'000'000.0;


Timer::Timer()
    : lastTime_(SDL_GetTicksNS())
{
}

double Timer::tick()
{
    const std::uint64_t currentTime = SDL_GetTicksNS();

    const double deltaTime =
        static_cast<double>(currentTime - lastTime_)
        / nanosecondsPerSecond;

    lastTime_ = currentTime;

    return deltaTime;
}