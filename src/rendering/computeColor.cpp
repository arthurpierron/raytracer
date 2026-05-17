/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** computeColor.cpp
*/

#include "rendering/computeColor.hpp"
#include "lights/PointLight.hpp"
#include <cmath>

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
    Color totalLight(scene.ambientIntensity, scene.ambientIntensity, scene.ambientIntensity);
    Color totalSpecular(0, 0, 0);
    double shininess = material.getShininess();
    double specCoeff = material.getSpecularCoeff();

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
        Vector3D toLight = light->getDirection(hit.point);
        Vector3D reflectDir = hit.normal * (2.0 * hit.normal.dot(toLight)) - toLight;
        double spec = std::pow(std::max(0.0, reflectDir.dot(viewDir)), shininess);
        totalSpecular = totalSpecular + light->getColor() * (light->getIntensity() * spec * specCoeff);
    }
    Color diffuse = material.shade(totalLight, hit.point);
    return clampColor(diffuse + totalSpecular);
}
