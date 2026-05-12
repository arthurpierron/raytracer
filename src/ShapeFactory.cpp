/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** ShapeFactory — Factory pattern
*/

#include "ShapeFactory.hpp"
#include "ParseUtils.hpp"
#include "ColoredShape.hpp"
#include "shapes/Sphere.hpp"
#include "shapes/Plane.hpp"
#include <cstring>
#include <stdexcept>

namespace RayTracer {

// ── plugin registry ───────────────────────────────────────────────────────────

std::unordered_map<std::string, CreateShapeWithConfigFn>& ShapeFactory::registry()
{
    static std::unordered_map<std::string, CreateShapeWithConfigFn> r;
    return r;
}

void ShapeFactory::registerPlugin(const std::string& type, CreateShapeWithConfigFn fn)
{
    registry()[type] = fn;
}

// ── libconfig → PluginConfig ──────────────────────────────────────────────────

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
    return pc;
}

// ── create ────────────────────────────────────────────────────────────────────

std::unique_ptr<IShape> ShapeFactory::create(const std::string& type,
                                              const libconfig::Setting& cfg)
{
    // Plugin registry takes priority over built-in implementations
    auto it = registry().find(type);
    if (it != registry().end()) {
        PluginConfig pc = toPluginConfig(cfg);
        return std::unique_ptr<IShape>(it->second(&pc));
    }

    // Built-in fallback
    Vector3D color = readColor(cfg["color"]);

    if (type == "sphere") {
        Vector3D center(readDouble(cfg["x"]), readDouble(cfg["y"]), readDouble(cfg["z"]));
        double   radius = readDouble(cfg["r"]);
        return std::make_unique<ColoredShape>(std::make_unique<Sphere>(center, radius), color);
    }

    if (type == "plane") {
        std::string axis     = cfg["axis"].c_str();
        double      position = readDouble(cfg["position"]);
        return std::make_unique<ColoredShape>(std::make_unique<Plane>(axis, position), color);
    }

    if (type == "cylinder")
        throw std::runtime_error("Cylinder not yet implemented — waiting for P2 header");

    if (type == "cone")
        throw std::runtime_error("Cone not yet implemented — waiting for P2 header");

    throw std::runtime_error("ShapeFactory: unknown shape type '" + type + "'");
}

} // namespace RayTracer
