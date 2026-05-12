/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Sphere implementation
*/

#include "shapes/Sphere.hpp"
#include <cmath>
#include <algorithm>

namespace RayTracer {

Sphere::Sphere(Vector3D center, double radius)
    : _center(center), _radius(radius) {}

bool Sphere::intersect(const Ray& ray, Intersection& inter) const
{
    Vector3D L = ray.origin - _center;

    double a = ray.direction.dot(ray.direction);
    double b = 2.0 * ray.direction.dot(L);
    double c = L.dot(L) - (_radius * _radius);
    double delta = b * b - 4.0 * a * c;

    if (delta < 0.0)
        return false;

    double t1 = (-b - std::sqrt(delta)) / (2.0 * a);
    double t2 = (-b + std::sqrt(delta)) / (2.0 * a);

    double t = -1.0;
    if (t1 > 0.0 && t2 > 0.0) t = std::min(t1, t2);
    else if (t1 > 0.0)         t = t1;
    else if (t2 > 0.0)         t = t2;

    if (t < 0.0)
        return false;

    inter.hit    = true;
    inter.t      = t;
    inter.point  = ray.pointAt(t);
    inter.normal = (inter.point - _center).normalize();
    inter.shape  = this;
    return true;
}

} // namespace RayTracer
