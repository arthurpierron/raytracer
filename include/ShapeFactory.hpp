/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** ShapeFactory
*/

#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <libconfig.h++>
#include "interfaces/IShape.hpp"
#include "PluginConfig.hpp"

namespace RayTracer {

class ShapeFactory {
public:
    static std::unique_ptr<IShape> create(const std::string& type,
                                          const libconfig::Setting& cfg);
    static void registerPlugin(const std::string& type, CreateShapeWithConfigFn fn);

private:
    static std::unordered_map<std::string, CreateShapeWithConfigFn>& registry();
    static PluginConfig toPluginConfig(const libconfig::Setting& cfg);
};

} // namespace RayTracer
