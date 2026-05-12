/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Camera.cpp
*/

#include "rendering/Camera.hpp"

Camera::Camera(Vector3D origin, Vector3D rotation, double fov, double aspect_ratio) 
    : origin(origin), rotation(rotation), aspect_ratio(aspect_ratio) 
{
    double fov_radians = fov * M_PI / 180.0;
    this->fov_scale = std::tan(fov_radians / 2.0);
}

Ray Camera::getRay(double u, double v) const {
    double px = (2.0 * u - 1.0) * aspect_ratio * fov_scale;
    double py = (1.0 - 2.0 * v) * fov_scale;

    Vector3D dir(px, py, -1.0);

    double radX = rotation.x * M_PI / 180.0;
    double radY = rotation.y * M_PI / 180.0;
    double radZ = rotation.z * M_PI / 180.0;

    double tempY = dir.y * std::cos(radX) - dir.z * std::sin(radX);
    double tempZ = dir.y * std::sin(radX) + dir.z * std::cos(radX);
    dir.y = tempY;
    dir.z = tempZ;

    double tempX = dir.x * std::cos(radY) + dir.z * std::sin(radY);
    tempZ = -dir.x * std::sin(radY) + dir.z * std::cos(radY);
    dir.x = tempX;
    dir.z = tempZ;

    tempX = dir.x * std::cos(radZ) - dir.y * std::sin(radZ);
    tempY = dir.x * std::sin(radZ) + dir.y * std::cos(radZ);
    dir.x = tempX;
    dir.y = tempY;

    return Ray(origin, dir.normalize());
}