/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Plane implementation — axis "X"/"Y"/"Z" + scalar position
*/

#include "shapes/Plane.hpp"
#include <cmath>
#include <stdexcept>

namespace RayTracer {

Plane::Plane(const std::string& axis, double position)
{
    if (axis == "X") {
        _normal = Vector3D(1, 0, 0);
        _point  = Vector3D(position, 0, 0);
    } else if (axis == "Y") {
        _normal = Vector3D(0, 1, 0);
        _point  = Vector3D(0, position, 0);
    } else if (axis == "Z") {
        _normal = Vector3D(0, 0, 1);
        _point  = Vector3D(0, 0, position);
    } else {
        throw std::invalid_argument("Plane axis must be 'X', 'Y', or 'Z', got: " + axis);
    }
}

bool Plane::intersect(const Ray& ray, Intersection& inter) const
{
    double denom = ray.direction.dot(_normal);
    if (std::abs(denom) < 1e-6)
        return false;

    double t = (_point - ray.origin).dot(_normal) / denom;
    if (t < 0.0)
        return false;

    inter.hit    = true;
    inter.t      = t;
    inter.point  = ray.pointAt(t);
    inter.normal = denom > 0.0 ? _normal * -1.0 : _normal;
    inter.shape  = this;
    return true;
}

} // namespace RayTracer
