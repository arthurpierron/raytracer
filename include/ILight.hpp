/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** ILight.hpp
*/

#pragma once
#include "Vector3D.hpp"

class ILight {
public:
    virtual ~ILight() = default;
    virtual Vector3D getColor() const = 0;

    virtual Vector3D getDirection(const Vector3D& hitPoint) const = 0;
};