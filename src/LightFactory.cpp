/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** LightFactory — Factory pattern
*/

#include "LightFactory.hpp"
#include "ParseUtils.hpp"
#include "lights/PointLight.hpp"
#include "lights/DirectionalLight.hpp"
#include "lights/AmbientLight.hpp"
#include "scene/Color.hpp"
#include <stdexcept>

namespace RayTracer {

std::shared_ptr<ILight> LightFactory::create(const std::string& type,
                                              const libconfig::Setting& cfg)
{
    if (type == "point") {
        Vector3D pos(readDouble(cfg["x"]), readDouble(cfg["y"]), readDouble(cfg["z"]));
        return std::make_shared<PointLight>(pos, Color(255, 255, 255), 1.0);
    }

    if (type == "directional") {
        Vector3D dir(readDouble(cfg["x"]), readDouble(cfg["y"]), readDouble(cfg["z"]));
        return std::make_shared<DirectionalLight>(dir, Color(255, 255, 255), 1.0);
    }

    if (type == "ambient") {
        double intensity = readDouble(cfg);
        return std::make_shared<AmbientLight>(Color(255, 255, 255), intensity);
    }

    throw std::runtime_error("LightFactory: unknown light type '" + type + "'");
}

} // namespace RayTracer
