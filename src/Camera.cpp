/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Camera.cpp
*/

#include "rendering/Camera.hpp"

Camera::Camera(Vector3D origin, double fov, double aspect_ratio) 
    : origin(origin), aspect_ratio(aspect_ratio) 
{
    double fov_radians = fov * M_PI / 180.0;
    this->fov_scale = std::tan(fov_radians / 2.0);
}

Ray Camera::getRay(double u, double v) const {
    double px = (2.0 * u - 1.0) * aspect_ratio * fov_scale;
    double py = (1.0 - 2.0 * v) * fov_scale;

    Vector3D direction(px, py, -1.0);

    return Ray(origin, direction.normalize());
}