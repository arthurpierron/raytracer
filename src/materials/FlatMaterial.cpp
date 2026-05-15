/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** FlatMaterial.cpp
*/

#include "materials/FlatMaterial.hpp"

FlatMaterial::FlatMaterial(const Color& albedo, double shininess, double specularCoeff)
    : _albedo(albedo), _shininess(shininess), _specularCoeff(specularCoeff)
{}

Color FlatMaterial::shade(const Color& lightContribution, const Vector3D&) const
{
    return colorMul(_albedo, lightContribution);
}

Color FlatMaterial::getAlbedo() const
{
    return _albedo;
}

double FlatMaterial::getShininess() const
{
    return _shininess;
}

double FlatMaterial::getSpecularCoeff() const
{
    return _specularCoeff;
}

