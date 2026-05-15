/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** ChessboardMaterial.cpp
*/

#include "materials/ChessboardMaterial.hpp"
#include <cmath>

ChessboardMaterial::ChessboardMaterial(const Color& colorA, const Color& colorB, double scale)
    : _colorA(colorA), _colorB(colorB), _scale(scale)
{}

Color ChessboardMaterial::shade(const Color& lightContribution, const Vector3D& point) const
{
    int int_x = (int)std::floor(point.x * _scale);
    int int_y = (int)std::floor(point.y * _scale);
    int int_z = (int)std::floor(point.z * _scale);
    bool even = (int_x + int_y + int_z) % 2 == 0;

    return colorMul(even ? _colorA : _colorB, lightContribution);
}

Color ChessboardMaterial::getAlbedo() const
{
    return _colorA;
}

double ChessboardMaterial::getShininess() const
{
    return 32.0;
}

double ChessboardMaterial::getSpecularCoeff() const
{
    return 0.3;
}

