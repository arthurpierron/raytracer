/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Sphere (RayTracer namespace — binary version with proper constructor)
*/

#pragma once

#include "interfaces/IShape.hpp"

namespace RayTracer {

class Sphere : public IShape {
public:
    Sphere(Vector3D center, double radius);
    bool intersect(const Ray& ray, Intersection& inter) const override;

private:
    Vector3D _center;
    double   _radius;
};

} // namespace RayTracer
