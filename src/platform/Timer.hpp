#pragma once

#include <cstdint>

class Timer
{
public:
    Timer();

    double tick();

private:
    std::uint64_t lastTime_;
};