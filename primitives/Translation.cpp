/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Translation.cpp
*/

#include "interfaces/IShape.hpp"

class Translation : public IShape {
private:
    IShape* shape;
    Vector3D offset;

public:
    Translation(IShape* s, Vector3D t) : shape(s), offset(t) {}
    ~Translation() {
        delete shape;
    }

    bool intersect(const Ray& ray, Intersection& inter) const override {
        Ray localRay(ray.origin - offset, ray.direction);
        if (shape->intersect(localRay, inter)) {
            inter.point = inter.point + offset;
            return true;
        }
        return false;
    }
};