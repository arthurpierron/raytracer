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

// ── camera ───────────────────────────────────────────────────────────────────

Camera SceneParser::parseCamera(const libconfig::Setting& s)
{
    Camera cam;

    const libconfig::Setting& res = s["resolution"];
    cam.width  = static_cast<int>(res["width"]);
    cam.height = static_cast<int>(res["height"]);

    cam.position    = readVec3(s["position"]);
    cam.rotation    = readVec3(s["rotation"]);
    cam.fieldOfView = readDouble(s["fieldOfView"]);

    return cam;
}

// ── primitives ───────────────────────────────────────────────────────────────

void SceneParser::parsePrimitives(const libconfig::Setting& s, SceneBuilder& builder)
{
    static const char* sections[] = { "spheres", "planes", "cylinders", "cones", nullptr };
    static const char* keys[]     = { "sphere",  "plane",  "cylinder",  "cone",  nullptr };

    for (int t = 0; sections[t] != nullptr; ++t) {
        if (!s.exists(sections[t]))
            continue;
        const libconfig::Setting& list = s[sections[t]];
        for (int i = 0; i < list.getLength(); ++i)
            builder.addShape(ShapeFactory::create(keys[t], list[i]));
    }
}

// ── lights ───────────────────────────────────────────────────────────────────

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

// ── entry point ───────────────────────────────────────────────────────────────

Scene SceneParser::parseFile(const std::string& filepath)
{
    libconfig::Config cfg;
    cfg.readFile(filepath.c_str());

    SceneBuilder builder;

    builder.setCamera(parseCamera(cfg.lookup("camera")));

    if (cfg.exists("primitives"))
        parsePrimitives(cfg.lookup("primitives"), builder);

    if (cfg.exists("lights"))
        parseLights(cfg.lookup("lights"), builder);

    return builder.build();
}

} // namespace RayTracer
