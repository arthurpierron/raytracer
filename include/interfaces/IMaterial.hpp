/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** IMaterial.hpp
*/

#pragma once
#include "scene/Color.hpp"
#include "math/Vector3D.hpp"

class IMaterial {
public:
    virtual ~IMaterial() = default;
    virtual Color shade(const Color& lightContribution, const Vector3D& point) const = 0;
    virtual Color getAlbedo() const = 0;
    virtual double getShininess() const = 0;
    virtual double getSpecularCoeff() const = 0;
};
