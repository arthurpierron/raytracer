/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** ChessboardMaterial.hpp
*/

#pragma once
#include "interfaces/IMaterial.hpp"

class ChessboardMaterial : public IMaterial {
public:
    ChessboardMaterial(const Color& colorA, const Color& colorB, double scale = 1.0);

    Color shade(const Color& lightContribution, const Vector3D& point) const override;
    Color getAlbedo() const override;
    double getShininess() const override;
    double getSpecularCoeff() const override;

private:
    Color _colorA;
    Color _colorB;
    double _scale;
};
