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
    static const char* sections[] = { "spheres", "planes", "cylinders", "cones", "triangles", nullptr };
    static const char* keys[]     = { "sphere",  "plane",  "cylinder",  "cone",  "triangle",  nullptr };

    for (int t = 0; sections[t] != nullptr; ++t) {
        if (!s.exists(sections[t]))
            continue;
        const libconfig::Setting& list = s[sections[t]];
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

    static const char* types[] = { "point", "directional", nullptr };

    for (int t = 0; types[t] != nullptr; ++t) {
        if (!s.exists(types[t]))
            continue;
        const libconfig::Setting& list = s[types[t]];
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
