/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Cone.cpp
*/

#include "interfaces/IShape.hpp"
#include "PluginConfig.hpp"
#include <cmath>
#include <algorithm>

class Cone : public IShape {
private:
    Vector3D center;
    double angle;
    double k2;
    double min_y;
    double max_y;

public:
    Cone(Vector3D c, double a, double height = 2.0) : center(c), angle(a), min_y(0.0), max_y(height) {
        double k = std::tan(angle);
        k2 = k * k;
    }

    bool intersect(const Ray& ray, Intersection& inter) const override {
        double ox = ray.origin.x - center.x;
        double oy = ray.origin.y - center.y;
        double oz = ray.origin.z - center.z;
        
        double dx = ray.direction.x;
        double dy = ray.direction.y;
        double dz = ray.direction.z;

        double a = (dx * dx) + (dz * dz) - (k2 * dy * dy);
        double b = 2.0 * ((ox * dx) + (oz * dz) - (k2 * oy * dy));
        double c = (ox * ox) + (oz * oz) - (k2 * oy * oy);

        if (std::abs(a) < 1e-6) {
            if (std::abs(b) > 1e-6) {
                double t = -c / b;
                double y = oy + t * dy;
                if (t > 0.0 && y >= min_y && y <= max_y) {
                    inter.hit = true;
                    inter.t = t;
                    inter.point = ray.pointAt(t);
                    inter.shape = this;
                    
                    double rel_y = inter.point.y - center.y;
                    double normal_y = rel_y > 0.0 ? -rel_y * k2 : rel_y * k2;
                    Vector3D rawNormal(inter.point.x - center.x, normal_y, inter.point.z - center.z);
                    inter.normal = rawNormal.normalize();
                    return true;
                }
            }
            return false;
        }
        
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
        if (valid1 && valid2)
            t_hit = std::min(t1, t2);
        else if (valid1)
            t_hit = t1;
        else if (valid2)
            t_hit = t2;

        if (t_hit < 0.0)
            return false;

        inter.hit = true;
        inter.t = t_hit;
        inter.point = ray.pointAt(t_hit);

        double rel_y = inter.point.y - center.y;
        double normal_y = rel_y > 0.0 ? -rel_y * k2 : rel_y * k2;
        Vector3D rawNormal(inter.point.x - center.x, normal_y, inter.point.z - center.z);
        
        inter.normal = rawNormal.normalize();
        inter.shape = this;

        return true;
    }
};

extern "C" {
    IShape* createShape() {
        return new Cone(Vector3D(0,0,0), M_PI / 4.0, 2.0);
    }

    const char* getShapeType() {
        return "cone";
    }

    IShape* createShapeWithConfig(const PluginConfig* p) {
        return new Cone(Vector3D(p->x, p->y, p->z), p->r, (p->h > 0.0 ? p->h : 2.0) * p->sy);
    }
}