/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Camera
*/

#pragma once

#include "math/Vector3D.hpp"

namespace RayTracer {

struct Camera {
    int     width        = 800;
    int     height       = 600;
    Vector3D position    = {0, 0, 0};
    Vector3D rotation    = {0, 0, 0};
    double  fieldOfView  = 72.0;
};

} // namespace RayTracer
