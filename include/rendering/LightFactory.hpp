/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** LightFactory.hpp
*/

#pragma once
#include "interfaces/ILight.hpp"
#include "scene/Color.hpp"
#include <memory>
#include <string>
#include <map>
#include <functional>

struct LightConfig {
    Color color        = Color(1.0, 1.0, 1.0);
    double intensity   = 1.0;
    Vector3D direction = Vector3D(0, -1, 0);
    Vector3D position  = Vector3D(0, 0, 0);
};

class LightFactory {
public:
    using Creator = std::function<std::shared_ptr<ILight>(const LightConfig&)>;

    static void registerLight(const std::string& type, Creator creator);
    static std::shared_ptr<ILight> create(const std::string& type, const LightConfig& config);
    static void registerDefaults();

private:
    static std::map<std::string, Creator>& registry();
};
