/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Scene
*/

#pragma once

#include <vector>
#include <memory>
#include <ostream>
#include "interfaces/IShape.hpp"
#include "interfaces/ILight.hpp"
#include "Camera.hpp"

namespace RayTracer {

struct Scene {
    Camera camera;
    std::vector<std::shared_ptr<IShape>>  shapes;
    std::vector<std::shared_ptr<ILight>>  lights;
    double ambientIntensity = 0.0;
    double diffuseIntensity = 0.0;

    void render(std::ostream& out) const;
};

} // namespace RayTracer
