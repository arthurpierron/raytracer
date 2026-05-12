/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Cylinder.cpp
*/

#include "interfaces/IShape.hpp"
#include "PluginConfig.hpp"

class Cylinder : public IShape {
private:
    double radius;

public:
    Cylinder(double r) : radius(r) {}

    bool intersect(const Ray& ray, Intersection& inter) const override {
        double ox = ray.origin.x;
        double oz = ray.origin.z;
        double dx = ray.direction.x;
        double dz = ray.direction.z;

        double a = (dx * dx) + (dz * dz);

        if (std::abs(a) < 1e-6)
            return false;

        double b = 2.0 * ((ox * dx) + (oz * dz));
        double c = (ox * ox) + (oz * oz) - (radius * radius);
        double delta = (b * b) - (4.0 * a * c);

        if (delta < 0.0)
            return false;

        double t1 = (-b - std::sqrt(delta)) / (2.0 * a);
        double t2 = (-b + std::sqrt(delta)) / (2.0 * a);

        double t_hit = -1.0;
        if (t1 > 0.0 && t2 > 0.0) {
            t_hit = std::min(t1, t2);
        } else if (t1 > 0.0) {
            t_hit = t1;
        } else if (t2 > 0.0) {
            t_hit = t2;
        }

        if (t_hit < 0.0)
            return false;

        inter.hit = true;
        inter.t = t_hit;
        inter.point = ray.pointAt(t_hit);

        Vector3D rawNormal(inter.point.x, 0.0, inter.point.z);
        inter.normal = rawNormal.normalize();
        
        inter.shape = this;

        return true;
    }
};

extern "C" {
    IShape* createShape() {
        return new Cylinder(1.0);
    }

    const char* getShapeType() {
        return "cylinder";
    }

    IShape* createShapeWithConfig(const PluginConfig* p) {
        return new Cylinder(p->r);
    }
}