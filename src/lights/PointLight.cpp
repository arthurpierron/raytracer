/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** PointLight.cpp
*/

#include "lights/PointLight.hpp"
#include <algorithm>

PointLight::PointLight(const Vector3D& position, const Color& color, double intensity)
    : _position(position), _color(color), _intensity(intensity)
{}

Color PointLight::getColor() const
{
    return _color;
}

Vector3D PointLight::getDirection(const Vector3D& hitPoint) const
{
    return (_position - hitPoint).normalize();
}

double PointLight::getIntensity() const
{
    return _intensity;
}

double PointLight::distanceTo(const Vector3D& point) const
{
    return (_position - point).length();
}

Color PointLight::compute(const Vector3D& point, const Vector3D& normal, const Vector3D&) const
{
    Vector3D toLight = _position - point;
    double distance  = toLight.length();
    Vector3D dir     = toLight / distance;

    double diffuse     = std::max(0.0, normal.dot(dir));
    double attenuation = 1.0 / (distance * distance);

    return _color * (_intensity * diffuse * attenuation);
}

bool PointLight::castsShadow() const
{
    return true;
}
