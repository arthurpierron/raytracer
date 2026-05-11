/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** FlatMaterial.hpp
*/

#pragma once
#include "interfaces/IMaterial.hpp"

class FlatMaterial : public IMaterial {
public:
    FlatMaterial(const Color& albedo);
    Color shade(const Color& lightContribution) const override;
    Color getAlbedo() const override;

private:
    Color _albedo;
};
