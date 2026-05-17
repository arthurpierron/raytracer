/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** ShapeFactory
*/

#include "ShapeFactory.hpp"
#include "ParseUtils.hpp"
#include "ColoredShape.hpp"
#include "Translation.hpp"
#include "Rotation.hpp"
#include "Scale.hpp"
#include "materials/ChessboardMaterial.hpp"
#include "materials/FlatMaterial.hpp"
#include "MaterialShape.hpp"
#include "scene/Color.hpp"
#include <cstring>
#include <stdexcept>
#include <cmath>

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
    if (cfg.exists("rotation")) {
        pc.rx = readDouble(cfg["rotation"]["x"]) * M_PI / 180.0;
        pc.ry = readDouble(cfg["rotation"]["y"]) * M_PI / 180.0;
        pc.rz = readDouble(cfg["rotation"]["z"]) * M_PI / 180.0;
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

    Color baseColor(pc.color[0] / 255.0, pc.color[1] / 255.0, pc.color[2] / 255.0);

    IShape* shape = it->second(&pc);
    if (pc.sx != 1.0 || pc.sy != 1.0 || pc.sz != 1.0) {
        shape = new Scale(shape, Vector3D(pc.sx, pc.sy, pc.sz));
    }
    if (pc.rx != 0.0 || pc.ry != 0.0 || pc.rz != 0.0) {
        shape = new Rotation(shape, Vector3D(pc.rx, pc.ry, pc.rz));
    }
    if (pc.x != 0.0 || pc.y != 0.0 || pc.z != 0.0) {
        shape = new Translation(shape, Vector3D(pc.x, pc.y, pc.z));
    }
    std::string matType = "flat";
    if (cfg.exists("material")) {
        matType = cfg["material"].c_str();
    }

    std::shared_ptr<IMaterial> material;
    if (matType == "chessboard") {
        material = std::make_shared<ChessboardMaterial>(baseColor, Color(1.0, 1.0, 1.0), 1.0);
    } else {
        material = std::make_shared<FlatMaterial>(baseColor);
    }
    return std::make_unique<ColoredShape>(
        std::make_unique<MaterialShape>(std::unique_ptr<IShape>(shape), material),
        color
    );
}
} 
