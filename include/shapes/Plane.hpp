/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Plane — axis-based constructor matching the .cfg format (axis + position)
*/

#pragma once

#include <string>
#include "interfaces/IShape.hpp"

namespace RayTracer {

class Plane : public IShape {
public:
    // axis: "X", "Y", or "Z" ; position: offset along that axis
    Plane(const std::string& axis, double position);
    bool intersect(const Ray& ray, Intersection& inter) const override;

private:
    Vector3D _point;
    Vector3D _normal;
};

} // namespace RayTracer
