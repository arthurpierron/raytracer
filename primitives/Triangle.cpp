/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Triangle.cpp
*/

#include "interfaces/IShape.hpp"
#include "PluginConfig.hpp"

class Triangle : public IShape {
private:
    Vector3D v0, v1, v2;
    Vector3D edge1, edge2;
    Vector3D normal;

public:
    Triangle(Vector3D a, Vector3D b, Vector3D c) : v0(a), v1(b), v2(c) {
        edge1 = Vector3D(v1.x - v0.x, v1.y - v0.y, v1.z - v0.z);
        edge2 = Vector3D(v2.x - v0.x, v2.y - v0.y, v2.z - v0.z);
        
        Vector3D crossProduct(
            edge1.y * edge2.z - edge1.z * edge2.y,
            edge1.z * edge2.x - edge1.x * edge2.z,
            edge1.x * edge2.y - edge1.y * edge2.x
        );
        normal = crossProduct.normalize();
    }

    bool intersect(const Ray& ray, Intersection& inter) const override {
        Vector3D h(
            ray.direction.y * edge2.z - ray.direction.z * edge2.y,
            ray.direction.z * edge2.x - ray.direction.x * edge2.z,
            ray.direction.x * edge2.y - ray.direction.y * edge2.x
        );

        double a = (edge1.x * h.x) + (edge1.y * h.y) + (edge1.z * h.z);

        if (a > -1e-6 && a < 1e-6)
            return false;

        double f = 1.0 / a;
        Vector3D s(ray.origin.x - v0.x, ray.origin.y - v0.y, ray.origin.z - v0.z);
        
        double u = f * ((s.x * h.x) + (s.y * h.y) + (s.z * h.z));
        if (u < 0.0 || u > 1.0)
            return false;

        Vector3D q(
            s.y * edge1.z - s.z * edge1.y,
            s.z * edge1.x - s.x * edge1.z,
            s.x * edge1.y - s.y * edge1.x
        );
        
        double v = f * ((ray.direction.x * q.x) + (ray.direction.y * q.y) + (ray.direction.z * q.z));
        if (v < 0.0 || u + v > 1.0)
            return false;

        double t = f * ((edge2.x * q.x) + (edge2.y * q.y) + (edge2.z * q.z));

        if (t > 1e-6) {
            inter.hit = true;
            inter.t = t;
            inter.point = ray.pointAt(t);
            inter.normal = normal;
            inter.shape = this;
            return true;
        }

        return false;
    }
};

extern "C" {
    IShape* createShape() {
        return new Triangle(
            Vector3D(0, 1, 0),
            Vector3D(-1, -1, 0),
            Vector3D(1, -1, 0)
        );
    }

    const char* getShapeType() {
        return "triangle";
    }

    IShape* createShapeWithConfig(const PluginConfig* p) {
        return new Triangle(
            Vector3D(p->v0[0] * p->sx, p->v0[1] * p->sy, p->v0[2] * p->sz),
            Vector3D(p->v1[0] * p->sx, p->v1[1] * p->sy, p->v1[2] * p->sz),
            Vector3D(p->v2[0] * p->sx, p->v2[1] * p->sy, p->v2[2] * p->sz)
        );
    }
}