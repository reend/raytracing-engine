#pragma once

#include <cstdint>
#include <vector>

class Framebuffer
{
public:
    Framebuffer(int width, int height);

    void clear(std::uint32_t color);

    void putPixel(
        int x,
        int y,
        std::uint32_t color
    );

    void drawRect(
        int x,
        int y,
        int width,
        int height,
        std::uint32_t color
    );

    void drawLine(
        int x0,
        int y0,
        int x1,
        int y1,
        std::uint32_t color
    );

    const std::uint32_t* data() const;

    int width() const;
    int height() const;
    int pitch() const;

private:
    int width_;
    int height_;

    std::vector<std::uint32_t> pixels_;
};