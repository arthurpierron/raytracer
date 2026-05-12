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

SceneBuilder& SceneBuilder::setResolution(int width, int height)
{
    _width  = width;
    _height = height;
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
    if (_width <= 0 || _height <= 0)
        throw std::runtime_error("SceneBuilder: resolution must be positive ("
            + std::to_string(_width) + "x" + std::to_string(_height) + ")");

    Scene scene;
    scene.camera           = _camera;
    scene.width            = _width;
    scene.height           = _height;
    scene.shapes           = std::move(_shapes);
    scene.lights           = std::move(_lights);
    scene.ambientIntensity = _ambient;
    scene.diffuseIntensity = _diffuse;
    return scene;
}

} // namespace RayTracer
