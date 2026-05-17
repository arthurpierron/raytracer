/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** SceneParser — uses SceneBuilder to assemble the Scene
*/

#include "SceneParser.hpp"
#include "ParseUtils.hpp"
#include "ShapeFactory.hpp"
#include "LightFactory.hpp"
#include <vector>
#include <string>

namespace RayTracer {

void SceneParser::parseCamera(const libconfig::Setting& s, SceneBuilder& builder)
{
    const libconfig::Setting& res = s["resolution"];
    int width  = static_cast<int>(res["width"]);
    int height = static_cast<int>(res["height"]);

    double fov = readDouble(s["fieldOfView"]);
    Vector3D pos = readVec3(s["position"]);

    if (fov <= 0.0 || fov >= 180.0)
        throw std::runtime_error("SceneParser: fieldOfView must be in (0, 180)");
    if (width <= 0 || height <= 0)
        throw std::runtime_error("SceneParser: resolution must be positive");

    double aspect = static_cast<double>(width) / height;

    Vector3D rot(0, 0, 0);
    if (s.exists("rotation")) {
        const libconfig::Setting& rotSetting = s["rotation"];
        rot.x = rotSetting["x"];
        rot.y = rotSetting["y"];
        rot.z = rotSetting["z"];
    }

    builder.setCamera(Camera(pos, rot, fov, aspect));
    builder.setResolution(width, height);
}

void SceneParser::parsePrimitives(const libconfig::Setting& s, SceneBuilder& builder)
{
    const std::vector<std::string> sections = { "spheres", "planes", "cylinders", "cones", "triangles" };
    const std::vector<std::string> keys     = { "sphere",  "plane",  "cylinder",  "cone",  "triangle" };

    for (size_t t = 0; t < sections.size(); ++t) {
        if (!s.exists(sections[t].c_str()))
            continue;
        const libconfig::Setting& list = s[sections[t].c_str()];
        for (int i = 0; i < list.getLength(); ++i)
            builder.addShape(ShapeFactory::create(keys[t], list[i]));
    }
}

void SceneParser::parseLights(const libconfig::Setting& s, SceneBuilder& builder)
{
    if (s.exists("ambient"))
        builder.setAmbient(readDouble(s["ambient"]));

    if (s.exists("diffuse"))
        builder.setDiffuse(readDouble(s["diffuse"]));

    const std::vector<std::string> types = { "point", "directional" };

    for (size_t t = 0; t < types.size(); ++t) {
        if (!s.exists(types[t].c_str()))
            continue;
        const libconfig::Setting& list = s[types[t].c_str()];
        for (int i = 0; i < list.getLength(); ++i)
            builder.addLight(LightFactory::create(types[t], list[i]));
    }
}

Scene SceneParser::parseFile(const std::string& filepath)
{
    libconfig::Config cfg;
    cfg.readFile(filepath.c_str());

    SceneBuilder builder;

    parseCamera(cfg.lookup("camera"), builder);

    if (cfg.exists("primitives"))
        parsePrimitives(cfg.lookup("primitives"), builder);

    if (cfg.exists("lights"))
        parseLights(cfg.lookup("lights"), builder);

    return builder.build();
}

}
