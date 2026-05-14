/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** ShapeFactory
*/

#include "ShapeFactory.hpp"
#include "ParseUtils.hpp"
#include "ColoredShape.hpp"
#include <cstring>
#include <stdexcept>

namespace RayTracer {

std::unordered_map<std::string, CreateShapeWithConfigFn>& ShapeFactory::registry()
{
    static std::unordered_map<std::string, CreateShapeWithConfigFn> r;
    return r;
}

void ShapeFactory::registerPlugin(const std::string& type, CreateShapeWithConfigFn fn)
{
    registry()[type] = fn;
}

PluginConfig ShapeFactory::toPluginConfig(const libconfig::Setting& cfg)
{
    PluginConfig pc{};
    if (cfg.exists("x")) pc.x = readDouble(cfg["x"]);
    if (cfg.exists("y")) pc.y = readDouble(cfg["y"]);
    if (cfg.exists("z")) pc.z = readDouble(cfg["z"]);
    if (cfg.exists("r")) pc.r = readDouble(cfg["r"]);
    if (cfg.exists("position")) pc.r = readDouble(cfg["position"]);
    if (cfg.exists("axis")) {
        std::string a = cfg["axis"].c_str();
        std::strncpy(pc.axis, a.c_str(), 3);
        pc.axis[3] = '\0';
    }
    if (cfg.exists("color")) {
        pc.color[0] = static_cast<double>(static_cast<int>(cfg["color"]["r"]));
        pc.color[1] = static_cast<double>(static_cast<int>(cfg["color"]["g"]));
        pc.color[2] = static_cast<double>(static_cast<int>(cfg["color"]["b"]));
    }
    if (cfg.exists("h")) pc.h = readDouble(cfg["h"]);
    if (cfg.exists("scale")) {
        pc.sx = readDouble(cfg["scale"]["x"]);
        pc.sy = readDouble(cfg["scale"]["y"]);
        pc.sz = readDouble(cfg["scale"]["z"]);
    }
    if (cfg.exists("v0")) {
        pc.v0[0] = readDouble(cfg["v0"]["x"]);
        pc.v0[1] = readDouble(cfg["v0"]["y"]);
        pc.v0[2] = readDouble(cfg["v0"]["z"]);
    }
    if (cfg.exists("v1")) {
        pc.v1[0] = readDouble(cfg["v1"]["x"]);
        pc.v1[1] = readDouble(cfg["v1"]["y"]);
        pc.v1[2] = readDouble(cfg["v1"]["z"]);
    }
    if (cfg.exists("v2")) {
        pc.v2[0] = readDouble(cfg["v2"]["x"]);
        pc.v2[1] = readDouble(cfg["v2"]["y"]);
        pc.v2[2] = readDouble(cfg["v2"]["z"]);
    }
    return pc;
}

std::unique_ptr<IShape> ShapeFactory::create(const std::string& type,
                                              const libconfig::Setting& cfg)
{
    auto it = registry().find(type);
    if (it == registry().end())
        throw std::runtime_error("ShapeFactory: no plugin loaded for type '" + type + "'");

    PluginConfig pc = toPluginConfig(cfg);
    Vector3D color(pc.color[0], pc.color[1], pc.color[2]);
    return std::make_unique<ColoredShape>(
        std::unique_ptr<IShape>(it->second(&pc)), color);
}

} 
