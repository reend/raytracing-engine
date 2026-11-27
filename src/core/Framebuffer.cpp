#include "Framebuffer.hpp"

#include <algorithm>
#include <cmath>

Framebuffer::Framebuffer(int width, int height)
    : width_(width),
      height_(height),
      pixels_(width * height)
{
}

void Framebuffer::clear(std::uint32_t color)
{
    std::fill(pixels_.begin(), pixels_.end(), color);
}

void Framebuffer::putPixel(
    int x,
    int y,
    std::uint32_t color)
{
    if (x < 0 || x >= width_ ||
        y < 0 || y >= height_)
    {
        return;
    }

    pixels_[y * width_ + x] = color;
}

void Framebuffer::drawRect(
    int x,
    int y,
    int width,
    int height,
    std::uint32_t color)
{
    for (int dy = 0; dy < height; ++dy)
    {
        for (int dx = 0; dx < width; ++dx)
        {
            putPixel(x + dx, y + dy, color);
        }
    }
}

void Framebuffer::drawLine(
    int x0,
    int y0,
    int x1,
    int y1,
    std::uint32_t color)
{
    const int dx = x1 - x0;
    const int dy = y1 - y0;

    const int steps = std::max(
        std::abs(dx),
        std::abs(dy)
    );

    if (steps == 0)
    {
        putPixel(x0, y0, color);
        return;
    }

    const double xStep = static_cast<double>(dx) / steps;
    const double yStep = static_cast<double>(dy) / steps;

    double x = x0;
    double y = y0;

    for (int i = 0; i <= steps; ++i)
    {
        putPixel(
            static_cast<int>(std::round(x)),
            static_cast<int>(std::round(y)),
            color
        );

        x += xStep;
        y += yStep;
    }
}

const std::uint32_t* Framebuffer::data() const
{
    return pixels_.data();
}

int Framebuffer::width() const
{
    return width_;
}

int Framebuffer::height() const
{
    return height_;
}

int Framebuffer::pitch() const
{
    return width_ * sizeof(std::uint32_t);
}