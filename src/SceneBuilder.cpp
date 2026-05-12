/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** SceneBuilder — Builder pattern
*/

#include "SceneBuilder.hpp"
#include <stdexcept>

namespace RayTracer {

SceneBuilder& SceneBuilder::setCamera(Camera cam)
{
    _camera    = cam;
    _cameraSet = true;
    return *this;
}

SceneBuilder& SceneBuilder::addShape(std::unique_ptr<IShape> shape)
{
    _shapes.push_back(std::move(shape));
    return *this;
}

SceneBuilder& SceneBuilder::addLight(std::shared_ptr<ILight> light)
{
    _lights.push_back(light);
    return *this;
}

SceneBuilder& SceneBuilder::setAmbient(double intensity)
{
    _ambient = intensity;
    return *this;
}

SceneBuilder& SceneBuilder::setDiffuse(double intensity)
{
    _diffuse = intensity;
    return *this;
}

Scene SceneBuilder::build()
{
    if (!_cameraSet)
        throw std::runtime_error("SceneBuilder: camera was never set");
    if (_camera.width <= 0 || _camera.height <= 0)
        throw std::runtime_error("SceneBuilder: resolution must be positive ("
            + std::to_string(_camera.width) + "x" + std::to_string(_camera.height) + ")");
    if (_camera.fieldOfView <= 0.0 || _camera.fieldOfView >= 180.0)
        throw std::runtime_error("SceneBuilder: fieldOfView must be in (0, 180), got "
            + std::to_string(_camera.fieldOfView));

    Scene scene;
    scene.camera            = _camera;
    scene.shapes            = std::move(_shapes);
    scene.lights            = std::move(_lights);
    scene.ambientIntensity  = _ambient;
    scene.diffuseIntensity  = _diffuse;
    return scene;
}

} // namespace RayTracer
