/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** DirectionalLight.cpp
*/

#include "lights/DirectionalLight.hpp"
#include <algorithm>

DirectionalLight::DirectionalLight(const Vector3D& direction, const Color& color, double intensity)
    : _direction(direction.normalize()), _color(color), _intensity(intensity)
{}

Color DirectionalLight::getColor() const
{
    return _color;
}

Vector3D DirectionalLight::getDirection(const Vector3D&) const
{
    return Vector3D(-_direction.x, -_direction.y, -_direction.z);
}

double DirectionalLight::getIntensity() const
{
    return _intensity;
}

Color DirectionalLight::compute(const Vector3D&, const Vector3D& normal, const Vector3D&) const
{
    Vector3D toLight(-_direction.x, -_direction.y, -_direction.z);
    double diffuse = std::max(0.0, normal.dot(toLight));
    return _color * (_intensity * diffuse);
}

bool DirectionalLight::castsShadow() const
{
    return true;
}
