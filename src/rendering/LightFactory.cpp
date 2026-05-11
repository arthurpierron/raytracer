/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** LightFactory.cpp
*/

#include "rendering/LightFactory.hpp"
#include "lights/AmbientLight.hpp"
#include "lights/DirectionalLight.hpp"
#include <stdexcept>

std::map<std::string, LightFactory::Creator>& LightFactory::registry()
{
    static std::map<std::string, Creator> instance;
    return instance;
}

void LightFactory::registerLight(const std::string& type, Creator creator)
{
    registry()[type] = creator;
}

std::shared_ptr<ILight> LightFactory::create(const std::string& type,
                                              const LightConfig& config)
{
    auto it = registry().find(type);
    if (it == registry().end())
        throw std::invalid_argument("LightFactory: unknown light type '" + type + "'");
    return it->second(config);
}

void LightFactory::registerDefaults()
{
    registerLight("ambient", [](const LightConfig& cfg) {
        return std::make_shared<AmbientLight>(cfg.color, cfg.intensity);
    });
    registerLight("directional", [](const LightConfig& cfg) {
        return std::make_shared<DirectionalLight>(cfg.direction, cfg.color, cfg.intensity);
    });
}
