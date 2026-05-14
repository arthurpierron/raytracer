/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Cylinder.cpp
*/

#include "interfaces/IShape.hpp"
#include "PluginConfig.hpp"
#include <cmath>
#include <algorithm>

class Cylinder : public IShape {
private:
    Vector3D center;
    double radius;
    double min_y;
    double max_y;

public:
    Cylinder(Vector3D c, double r, double height = 2.0) : center(c), radius(r) {
        min_y = -height / 2.0;
        max_y = height / 2.0;
    }

    bool intersect(const Ray& ray, Intersection& inter) const override {
        double ox = ray.origin.x - center.x;
        double oy = ray.origin.y - center.y;
        double oz = ray.origin.z - center.z;
        
        double dx = ray.direction.x;
        double dy = ray.direction.y;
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
        double y1 = oy + t1 * dy;
        double y2 = oy + t2 * dy;

        bool valid1 = (t1 > 0.0) && (y1 >= min_y && y1 <= max_y);
        bool valid2 = (t2 > 0.0) && (y2 >= min_y && y2 <= max_y);

        double t_hit = -1.0;
        if (valid1 && valid2) {
            t_hit = std::min(t1, t2);
        } else if (valid1) {
            t_hit = t1;
        } else if (valid2) {
            t_hit = t2;
        }

        if (t_hit < 0.0)
            return false;

        inter.hit = true;
        inter.t = t_hit;
        inter.point = ray.pointAt(t_hit);

        Vector3D rawNormal(inter.point.x - center.x, 0.0, inter.point.z - center.z);
        inter.normal = rawNormal.normalize();
        
        inter.shape = this;

        return true;
    }
};

extern "C" {
    IShape* createShape() {
        return new Cylinder(Vector3D(0,0,0), 1.0, 2.0);
    }

    const char* getShapeType() {
        return "cylinder";
    }

    IShape* createShapeWithConfig(const PluginConfig* p) {
        return new Cylinder(Vector3D(p->x, p->y, p->z), p->r * p->sx, (p->h > 0.0 ? p->h : 2.0) * p->sy);
    }
}