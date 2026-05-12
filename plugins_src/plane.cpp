/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Plane plugin — exposes the new plugin API
*/

#include "PluginConfig.hpp"
#include "ColoredShape.hpp"
#include "shapes/Plane.hpp"
#include <memory>
#include <string>

using namespace RayTracer;

extern "C" {

const char* getShapeType()
{
    return "plane";
}

IShape* createShapeWithConfig(const PluginConfig* p)
{
    std::string axis(p->axis[0] ? p->axis : "Z");
    Vector3D color(p->color[0], p->color[1], p->color[2]);
    // r is reused for scalar position (see ShapeFactory::toPluginConfig)
    auto plane = std::make_unique<Plane>(axis, p->r);
    return new ColoredShape(std::move(plane), color);
}

IShape* createShape()
{
    return new ColoredShape(
        std::make_unique<Plane>("Z", 0.0),
        Vector3D(255, 255, 255));
}

} // extern "C"
