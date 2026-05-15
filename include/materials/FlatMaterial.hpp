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
    FlatMaterial(const Color& albedo, double shininess = 32.0, double specularCoeff = 0.5);
    Color shade(const Color& lightContribution, const Vector3D& point) const override;
    Color getAlbedo() const override;
    double getShininess() const override;
    double getSpecularCoeff() const override;

private:
    Color  _albedo;
    double _shininess;
    double _specularCoeff;
};
