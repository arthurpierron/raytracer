/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** main.cpp
*/
#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include "math/Vector3D.hpp"
#include "math/Ray.hpp"
#include "interfaces/IShape.hpp"
#include "rendering/Camera.hpp"

// --- TEMPORAIRE---
#include "../primitives/Sphere.cpp"
#include "../primitives/Plan.cpp"
#include "../primitives/Cylinder.cpp"
#include "../primitives/Translation.cpp"
// -----------------

std::vector<IShape*> scene_objects;

Vector3D rayColor(const Ray& r, const std::vector<IShape*>& objects) {
    Intersection closest_inter;
    closest_inter.hit = false;
    double closest_so_far = 9999999.0;

    for (const IShape* obj : objects) {
        Intersection temp_inter;
        if (obj->intersect(r, temp_inter) && temp_inter.t < closest_so_far && temp_inter.t > 0.001) {
            closest_so_far = temp_inter.t;
            closest_inter = temp_inter;
        }
    }

    if (closest_inter.hit) {
        Vector3D n = closest_inter.normal;
        return 0.5 * Vector3D(n.x + 1, n.y + 1, n.z + 1);
    }

    Vector3D dir = r.direction;
    double t = 0.5 * (dir.y + 1.0);
    return (1.0 - t) * Vector3D(1.0, 1.0, 1.0) + t * Vector3D(0.5, 0.7, 1.0);
}

int main() {
    scene_objects.push_back(new Sphere(Vector3D(0.0, 0.0, -5.0), 1.0));
    scene_objects.push_back(new Plane(Vector3D(0.0, -1.0, 0.0), Vector3D(0.0, 1.0, 0.0)));
    scene_objects.push_back(new Translation(new Cylinder(1.0), Vector3D(0.0, 0.0, -5.0)));

    const int image_width = 800;
    const int image_height = 600;
    const double aspect_ratio = static_cast<double>(image_width) / image_height;
    
    Camera cam(Vector3D(0.0, 0.0, 0.0), 90.0, aspect_ratio);

    std::ofstream ppmFile("output.ppm");
    ppmFile << "P3\n" << image_width << " " << image_height << "\n255\n";

    for (int j = 0; j < image_height; ++j) {
        for (int i = 0; i < image_width; ++i) {
            double u = (i + 0.5) / image_width;
            double v = (j + 0.5) / image_height;

            Ray r = cam.getRay(u, v);

            Vector3D pixel_color = rayColor(r, scene_objects);

            int ir = static_cast<int>(255.999 * pixel_color.x);
            int ig = static_cast<int>(255.999 * pixel_color.y);
            int ib = static_cast<int>(255.999 * pixel_color.z);

            ppmFile << ir << " " << ig << " " << ib << "\n";
        }
    }
    ppmFile.close();
    return 0;
}