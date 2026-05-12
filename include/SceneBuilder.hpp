/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** SceneBuilder
*/

#pragma once

#include <memory>
#include <vector>
#include "scene/Scene.hpp"
#include "interfaces/IShape.hpp"
#include "interfaces/ILight.hpp"

namespace RayTracer {

class SceneBuilder {
public:
    SceneBuilder& setCamera(Camera cam);
    SceneBuilder& setResolution(int width, int height);
    SceneBuilder& addShape(std::unique_ptr<IShape> shape);
    SceneBuilder& addLight(std::shared_ptr<ILight> light);
    SceneBuilder& setAmbient(double intensity);
    SceneBuilder& setDiffuse(double intensity);

    Scene build();

private:
    Camera                               _camera;
    bool                                 _cameraSet = false;
    int                                  _width  = 0;
    int                                  _height = 0;
    std::vector<std::shared_ptr<IShape>> _shapes;
    std::vector<std::shared_ptr<ILight>> _lights;
    double _ambient = 0.0;
    double _diffuse = 0.0;
};

} // namespace RayTracer
