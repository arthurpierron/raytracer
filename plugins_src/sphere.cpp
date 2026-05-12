/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Sphere plugin — exposes the new plugin API
*/

#include "PluginConfig.hpp"
#include "ColoredShape.hpp"
#include "shapes/Sphere.hpp"
#include <memory>

using namespace RayTracer;

extern "C" {

const char* getShapeType()
{
    return "sphere";
}

IShape* createShapeWithConfig(const PluginConfig* p)
{
    Vector3D center(p->x, p->y, p->z);
    Vector3D color(p->color[0], p->color[1], p->color[2]);
    auto sphere = std::make_unique<Sphere>(center, p->r);
    return new ColoredShape(std::move(sphere), color);
}

// Legacy symbol — kept for backwards compat
IShape* createShape()
{
    return new ColoredShape(
        std::make_unique<Sphere>(Vector3D(0, 0, -5), 1.0),
        Vector3D(255, 255, 255));
}

} // extern "C"
