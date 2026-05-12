/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** IMaterial.hpp
*/

#pragma once
#include "scene/Color.hpp"

class IMaterial {
public:
    virtual ~IMaterial() = default;
    virtual Color shade(const Color& lightContribution) const = 0;
    virtual Color getAlbedo() const = 0;
};
