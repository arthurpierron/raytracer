/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Scene - stub (render sera implémenté par P1)
*/

#include "scene/Scene.hpp"
#include "rendering/computeColor.hpp"
#include "materials/FlatMaterial.hpp"
#include "interfaces/IMaterial.hpp"
#include <iostream>
#include <memory>

namespace RayTracer {

void Scene::render(std::ostream& out) const
{
    out << "P3\n" << width << " " << height << "\n255\n";

    std::cerr << "Génération de l'image (" << width << "x" << height << ")...\n";
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double u = (x + 0.5) / width;
            double v = (y + 0.5) / height;
            
            Ray ray = camera.getRay(u, v);

            Intersection closest;
            closest.hit = false;
            double closest_so_far = 9999999.0;

            for (const auto& shape : shapes) {
                Intersection inter;
                if (shape->intersect(ray, inter) && inter.t < closest_so_far && inter.t > 0.001) {
                    closest_so_far = inter.t;
                    closest = inter;
                }
            }

           if (closest.hit) {
                Color albedo(closest.color.x / 255.0, closest.color.y / 255.0, closest.color.z / 255.0);
                FlatMaterial fallback(albedo);
                const IMaterial& material = closest.material ? *closest.material : fallback;
                Color final_color = computeColor(ray, closest, material, *this);
                Color ambient_contrib = material.getAlbedo() * ambientIntensity;
                final_color = final_color + ambient_contrib;

                final_color = clampColor(final_color);

                int ir = static_cast<int>(final_color.x * 255.999);
                int ig = static_cast<int>(final_color.y * 255.999);
                int ib = static_cast<int>(final_color.z * 255.999);

                out << ir << " " << ig << " " << ib << "\n";
            } else {
                Vector3D dir = ray.direction;
                double t = 0.5 * (dir.y + 1.0);
                
                int ir = static_cast<int>(((1.0 - t) * 1.0 + t * 0.5) * 255.999);
                int ig = static_cast<int>(((1.0 - t) * 1.0 + t * 0.7) * 255.999);
                int ib = static_cast<int>(((1.0 - t) * 1.0 + t * 1.0) * 255.999);
                
                out << ir << " " << ig << " " << ib << "\n";
            }
        }
    }
    std::cerr << "\nTerminé !\n";
}

}
