/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Ishape.hpp
*/

#pragma once
#include "Ray.hpp"
#include "Intersection.hpp"
#include <cmath>
#include <algorithm>

class IShape {
public:
    virtual ~IShape() = default;

    virtual bool intersect(const Ray& ray, Intersection& inter) const = 0;
};