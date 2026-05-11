/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** ILight.hpp
*/

#pragma once
#include "math/Vector3D.hpp"

class ILight {
public:
    virtual ~ILight() = default;
    virtual Vector3D getColor() const = 0;
    virtual Vector3D getDirection(const Vector3D& hitPoint) const = 0;
    virtual double getIntensity() const = 0;
    virtual Vector3D compute(const Vector3D& point,
        const Vector3D& normal, const Vector3D& viewDir) const = 0;
    virtual bool castsShadow() const = 0;
};
