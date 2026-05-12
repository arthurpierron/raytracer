/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** computeColor.cpp
*/

#include "rendering/computeColor.hpp"
#include "lights/PointLight.hpp"

static const double SHADOW_EPSILON = 1e-4;

static bool isInShadow(const Ray& shadowRay, const RayTracer::Scene& scene, double maxDist)
{
    Intersection tmp;
    for (const auto& shape : scene.shapes) {
        if (shape->intersect(shadowRay, tmp) && tmp.t > SHADOW_EPSILON) {
            if (maxDist < 0 || tmp.t < maxDist)
                return true;
        }
    }
    return false;
}

Color computeColor(const Ray& ray, const Intersection& hit,
    const IMaterial& material, const RayTracer::Scene& scene)
{
    Vector3D viewDir = (ray.origin - hit.point).normalize();
    Color totalLight(0, 0, 0);

    for (const auto& light : scene.lights) {
        if (light->castsShadow()) {
            Vector3D toLight = light->getDirection(hit.point);
            Ray shadowRay(hit.point + hit.normal * SHADOW_EPSILON, toLight);
            double maxDist = -1;
            if (auto* pl = dynamic_cast<const PointLight*>(light.get()))
                maxDist = pl->distanceTo(hit.point);
            if (isInShadow(shadowRay, scene, maxDist))
                continue;
        }
        totalLight = totalLight + light->compute(hit.point, hit.normal, viewDir);
    }
    return clampColor(material.shade(totalLight));
}
