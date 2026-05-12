/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Plan.cpp
*/

#include "interfaces/IShape.hpp"
#include "PluginConfig.hpp"
#include <string>

class Plane : public IShape {
private:
    Vector3D point;
    Vector3D normal;

public:
    Plane(Vector3D p, Vector3D n) : point(p), normal(n.normalize()) {}

    bool intersect(const Ray& ray, Intersection& inter) const override {
        double denominator = ray.direction.dot(normal);
        if (std::abs(denominator) < 1e-6)
            return false;

        Vector3D originToPlane = point - ray.origin;
        double t_hit = originToPlane.dot(normal) / denominator;
        if (t_hit < 0.0)
            return false;

        inter.hit = true;
        inter.t = t_hit;
        inter.point = ray.pointAt(t_hit);
        
        if (denominator > 0.0) {
            inter.normal = normal * -1.0;
        } else {
            inter.normal = normal;
        }

        inter.shape = this;

        return true;
    }
};

extern "C" {
    IShape* createShape() {
        return new Plane(Vector3D(0.0, -2.0, 0.0), Vector3D(0.0, 1.0, 0.0));
    }

    const char* getShapeType() {
        return "plane";
    }

    IShape* createShapeWithConfig(const PluginConfig* p) {
        std::string axis(p->axis);
        Vector3D point, normal;
        if (axis == "X") {
            point  = Vector3D(p->r, 0, 0);
            normal = Vector3D(1, 0, 0);
        } else if (axis == "Y") {
            point  = Vector3D(0, p->r, 0);
            normal = Vector3D(0, 1, 0);
        } else {
            point  = Vector3D(0, 0, p->r);
            normal = Vector3D(0, 0, 1);
        }
        return new Plane(point, normal);
    }
}
