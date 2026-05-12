/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Ray.hpp
*/

#pragma once
#include "math/Vector3D.hpp"

class Ray {
    public:
        Vector3D origin;
        Vector3D direction;

        Ray() = default;
        Ray(const Vector3D& o, const Vector3D& d) : origin(o), direction(d) {}

        Vector3D pointAt(double t) const {
            return origin + (direction * t);
        }
};
