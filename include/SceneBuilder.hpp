/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Builder pattern — assembles and validates a Scene step by step
*/

#pragma once

#include <memory>
#include <vector>
#include "Scene.hpp"
#include "interfaces/IShape.hpp"
#include "interfaces/ILight.hpp"

namespace RayTracer {

class SceneBuilder {
public:
    SceneBuilder& setCamera(Camera cam);
    SceneBuilder& addShape(std::unique_ptr<IShape> shape);
    SceneBuilder& addLight(std::shared_ptr<ILight> light);
    SceneBuilder& setAmbient(double intensity);
    SceneBuilder& setDiffuse(double intensity);

    // Validates and returns the assembled Scene.
    // Throws std::runtime_error if the scene is invalid.
    Scene build();

private:
    Camera                               _camera;
    std::vector<std::shared_ptr<IShape>> _shapes;
    std::vector<std::shared_ptr<ILight>> _lights;
    double _ambient = 0.0;
    double _diffuse = 0.0;
    bool   _cameraSet = false;
};

} // namespace RayTracer
