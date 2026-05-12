/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Camera.hpp
*/

#pragma once
#include "math/Ray.hpp"
#include "math/Vector3D.hpp"
#include <cmath>

class Camera {
    public:
        Camera() : origin(Vector3D(0,0,0)), rotation(Vector3D(0,0,0)), aspect_ratio(1.0), fov_scale(1.0) {}
        Camera(Vector3D origin, Vector3D rotation, double fov, double aspect_ratio);
        Ray getRay(double u, double v) const;

    private:
        Vector3D origin;
        Vector3D rotation;
        double aspect_ratio;
        double fov_scale;
};