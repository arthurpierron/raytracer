/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** IShape.hpp
*/

#pragma once
#include "math/Ray.hpp"
#include "scene/Intersection.hpp"

class IShape {
    public:
        virtual ~IShape() = default;

        virtual bool intersect(const Ray& ray, Intersection& inter) const = 0;
};
