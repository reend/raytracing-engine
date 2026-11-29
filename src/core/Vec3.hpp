#pragma once
#include <cmath>

struct Vec3
{
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

constexpr Vec3 operator+(const Vec3& a, const Vec3& b)
{
    return {
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    };
}

constexpr Vec3 operator-(const Vec3& a, const Vec3& b)
{
    return {
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    };
}

constexpr Vec3 operator*(const Vec3& v, double scalar)
{
    return {
        v.x * scalar,
        v.y * scalar,
        v.z * scalar
    };
}

inline double length(const Vec3& v)
{
    return std::sqrt(
        v.x * v.x +
        v.y * v.y +
        v.z * v.z
    );
}

inline Vec3 normalize(const Vec3& v)
{
    const double len = length(v);

    if (len == 0.0)
    {
        return {};
    }

    return {
        v.x / len,
        v.y / len,
        v.z / len
    };
}

constexpr double dot(const Vec3& a, const Vec3& b)
{
    return a.x * b.x +
           a.y * b.y +
           a.z * b.z;
}

constexpr Vec3 reflect(const Vec3& direction, const Vec3& normal)
{
    return direction -
           normal * (2.0 * dot(direction, normal));
}