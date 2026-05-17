/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Sphere.cpp
*/

#include "interfaces/IShape.hpp"
#include "PluginConfig.hpp"

class Sphere : public IShape {
private:
    double radius;

public:
    Sphere(double r) :radius(r) {}

    bool intersect(const Ray& ray, Intersection& inter) const override {
        double a = ray.direction.dot(ray.direction);
        double b = 2.0 * ray.direction.dot(ray.origin);
        double c = ray.origin.dot(ray.origin) - (radius * radius);
        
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
        inter.normal = inter.point.normalize();
        inter.shape = this;
        return true;
    }
};

extern "C" {
    IShape* createShape() {
        return new Sphere(1.0);
    }

    const char* getShapeType() {
        return "sphere";
    }

    IShape* createShapeWithConfig(const PluginConfig* p) {
        return new Sphere(p->r);
    }
}
