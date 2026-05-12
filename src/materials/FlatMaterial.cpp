/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** FlatMaterial.cpp
*/

#include "materials/FlatMaterial.hpp"

FlatMaterial::FlatMaterial(const Color& albedo)
    : _albedo(albedo)
{}

Color FlatMaterial::shade(const Color& lightContribution) const
{
    return colorMul(_albedo, lightContribution);
}

Color FlatMaterial::getAlbedo() const
{
    return _albedo;
}
