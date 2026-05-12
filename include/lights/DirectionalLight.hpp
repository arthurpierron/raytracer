/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** DirectionalLight.hpp
*/

#pragma once
#include "interfaces/ILight.hpp"
#include "scene/Color.hpp"

class DirectionalLight : public ILight {
public:
    DirectionalLight(const Vector3D& direction, const Color& color, double intensity);
    Color getColor() const override;
    Vector3D getDirection(const Vector3D& hitPoint) const override;
    double getIntensity() const override;
    Color compute(const Vector3D& point,
                  const Vector3D& normal,
                  const Vector3D& viewDir) const override;
    bool castsShadow() const override;

private:
    Vector3D _direction;
    Color _color;
    double _intensity;
};
