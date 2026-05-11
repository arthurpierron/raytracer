/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** computeColor.cpp
*/

#include "rendering/computeColor.hpp"

Color computeColor(const Ray& ray,
                   const Intersection& hit,
                   const IMaterial& material,
                   const Scene& scene)
{
    Vector3D viewDir = (ray.origin - hit.point).normalize();
    Color totalLight(0, 0, 0);

    for (const auto& light : scene.lights)
        totalLight = totalLight + light->compute(hit.point, hit.normal, viewDir);

    return clampColor(material.shade(totalLight));
}
