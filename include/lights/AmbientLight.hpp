/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** AmbientLight.hpp
*/

#pragma once
#include "interfaces/ILight.hpp"
#include "scene/Color.hpp"

class AmbientLight : public ILight {
public:
    AmbientLight(const Color& color, double intensity);
    Color getColor() const override;
    Vector3D getDirection(const Vector3D& hitPoint) const override;
    double getIntensity() const override;
    Color compute(const Vector3D& point,
                  const Vector3D& normal,
                  const Vector3D& viewDir) const override;
    bool castsShadow() const override;

private:
    Color _color;
    double _intensity;
};
