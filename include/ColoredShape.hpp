/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Decorator pattern : wraps any IShape and injects color into Intersection
*/

#pragma once

#include <memory>
#include "interfaces/IShape.hpp"

class ColoredShape : public IShape {
public:
    ColoredShape(std::unique_ptr<IShape> shape, Vector3D color)
        : _shape(std::move(shape)), _color(color) {}

    bool intersect(const Ray& ray, Intersection& inter) const override
    {
        if (!_shape->intersect(ray, inter))
            return false;
        inter.color = _color;
        return true;
    }

    Vector3D getColor() const { return _color; }

private:
    std::unique_ptr<IShape> _shape;
    Vector3D _color;
};
