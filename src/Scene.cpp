/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Scene - stub (render sera implémenté par P1)
*/

#include "Scene.hpp"
#include <iostream>

namespace RayTracer {

void Scene::render(std::ostream& out) const
{
    // Stub PPM header — sera remplacé par le moteur de rendu (P1)
    out << "P3\n" << camera.width << " " << camera.height << "\n255\n";

    std::cerr << "[debug] camera: "
              << camera.width << "x" << camera.height
              << "  pos=(" << camera.position.x << "," << camera.position.y << "," << camera.position.z << ")"
              << "  fov=" << camera.fieldOfView
              << "  shapes=" << shapes.size()
              << "  lights=" << lights.size()
              << std::endl;

    for (int i = 0; i < camera.height; ++i)
        for (int j = 0; j < camera.width; ++j)
            out << "0 0 0\n";
}

} // namespace RayTracer
