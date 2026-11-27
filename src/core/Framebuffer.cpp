#include "Framebuffer.hpp"

#include <algorithm>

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