/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** SceneParser
*/

#pragma once

#include <string>
#include <libconfig.h++>
#include "scene/Scene.hpp"
#include "SceneBuilder.hpp"

namespace RayTracer {

class SceneParser {
public:
    Scene parseFile(const std::string& filepath);

private:
    void   parseCamera(const libconfig::Setting& s, SceneBuilder& builder);
    void   parsePrimitives(const libconfig::Setting& s, SceneBuilder& builder);
    void   parseLights(const libconfig::Setting& s, SceneBuilder& builder);
};

} // namespace RayTracer
