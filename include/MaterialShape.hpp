/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** MaterialShape.hpp
*/

#pragma once

#include <memory>
#include "interfaces/IShape.hpp"
#include "interfaces/IMaterial.hpp"
#include "scene/Intersection.hpp"

class MaterialShape : public IShape {
public:
    MaterialShape(std::unique_ptr<IShape> shape, std::shared_ptr<IMaterial> material)
        : _shape(std::move(shape)), _material(std::move(material)) {}

    bool intersect(const Ray& ray, Intersection& inter) const override
    {
        if (!_shape->intersect(ray, inter))
            return false;
        inter.material = _material.get();
        return true;
    }

    const IMaterial& getMaterial() const { return *_material; }

private:
    std::unique_ptr<IShape> _shape;
    std::shared_ptr<IMaterial> _material;
};
