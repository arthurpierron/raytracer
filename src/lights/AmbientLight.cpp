/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** AmbientLight.cpp
*/

#include "lights/AmbientLight.hpp"

AmbientLight::AmbientLight(const Color& color, double intensity)
    : _color(color), _intensity(intensity)
{}

Color AmbientLight::getColor() const
{
    return _color;
}

Vector3D AmbientLight::getDirection(const Vector3D&) const
{
    return Vector3D(0, 0, 0);
}

double AmbientLight::getIntensity() const
{
    return _intensity;
}

Color AmbientLight::compute(const Vector3D&, const Vector3D&, const Vector3D&) const
{
    return _color * _intensity;
}

bool AmbientLight::castsShadow() const
{
    return false;
}
