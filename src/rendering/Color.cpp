/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Color.cpp
*/

#include "scene/Color.hpp"
#include <algorithm>

Color clampColor(const Color& c)
{
    return Color(
        std::clamp(c.x, 0.0, 1.0),
        std::clamp(c.y, 0.0, 1.0),
        std::clamp(c.z, 0.0, 1.0)
    );
}

void colorToRGB(const Color& c, int& r, int& g, int& b)
{
    Color clamped = clampColor(c);
    r = static_cast<int>(clamped.x * 255.99);
    g = static_cast<int>(clamped.y * 255.99);
    b = static_cast<int>(clamped.z * 255.99);
}

Color colorMul(const Color& a, const Color& b)
{
    return Color(a.x * b.x, a.y * b.y, a.z * b.z);
}
