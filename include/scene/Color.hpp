/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Color.hpp
*/

#pragma once
#include "math/Vector3D.hpp"

using Color = Vector3D;

Color clampColor(const Color& c);
void colorToRGB(const Color& c, int& r, int& g, int& b);
Color colorMul(const Color& a, const Color& b);
