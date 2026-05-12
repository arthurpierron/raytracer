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
    // Stub PPM — remplacé par le moteur de rendu (P1)
    out << "P3\n" << width << " " << height << "\n255\n";

    std::cerr << "[debug] " << width << "x" << height
              << "  shapes=" << shapes.size()
              << "  lights=" << lights.size()
              << std::endl;

    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            out << "0 0 0\n";
}

} // namespace RayTracer
